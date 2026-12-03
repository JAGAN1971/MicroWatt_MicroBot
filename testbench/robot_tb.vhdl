library ieee;
use ieee.std_logic_1164.all;
use ieee.math_real.all;

library work;

entity robot_tb is
    generic (DISTANCE : integer := 100; SCALE : positive := 1; ARENA_MM : integer := 0; RANDOM_OBS : integer := 0; SEED : positive := 7; PIN_BASE : natural := 0; GAIN : positive := 1; TURN_GAIN : positive := 1);
end robot_tb;

architecture behave of robot_tb is
    signal clk, rst : std_logic;
    constant clk_period : time := 10 ns;

    signal gpio_out : std_ulogic_vector(31 downto 0);
    signal gpio_dir : std_ulogic_vector(31 downto 0);
    signal gpio_in  : std_ulogic_vector(31 downto 0);
    signal echo_s : std_ulogic;
    signal x_mm, y_mm, theta : real := 0.0;
    signal drive_l, drive_r, speed_l, speed_r : integer := 0;
    signal distance_cm : integer := DISTANCE;
begin

    soc0: entity work.soc
        generic map(
            SIM => true,
            MEMORY_SIZE => (384*1024),
            RAM_INIT_FILE => "main_ram.bin",
            CLK_FREQ => 100000000,
            HAS_GPIO => true,
            NGPIO => 32
            )
        port map(
            rst => rst,
            system_clk => clk,
            gpio_out => gpio_out,
            gpio_dir => gpio_dir,
            gpio_in => gpio_in
            );

    clk_process: process
    begin
        clk <= '0';
        wait for clk_period/2;
        clk <= '1';
        wait for clk_period/2;
    end process;

    rst_process: process
    begin
        rst <= '1';
        wait for 10*clk_period;
        rst <= '0';
        wait;
    end process;

    jtag: entity work.sim_jtag;

    gpio_report: process(gpio_out)
    begin
        report "GPIO_OUT changed to " & to_hstring(gpio_out) & " at " & time'image(now);
    end process;


    -- Ultrasonic sensor: TRIG = gpio_out(0), ECHO -> gpio_in(1)
    gen_in: for i in 0 to 31 generate
        g1: if i = PIN_BASE + 1 generate gpio_in(i) <= echo_s; end generate;
        g0: if i /= PIN_BASE + 1 generate gpio_in(i) <= '0'; end generate;
    end generate;

    sensor0: entity work.hcsr04 generic map (SCALE => SCALE)
        port map (
            trig => gpio_out(PIN_BASE),
            echo => echo_s,
            distance_cm => distance_cm
        );


    -- Motors: L in1=gpio_out(2) in2=(3) en=(6); R in1=(4) in2=(5) en=(7)
    hb_l: entity work.hbridge port map (in1 => gpio_out(PIN_BASE+2), in2 => gpio_out(PIN_BASE+3), en => gpio_out(PIN_BASE+6), drive => drive_l);
    hb_r: entity work.hbridge port map (in1 => gpio_out(PIN_BASE+4), in2 => gpio_out(PIN_BASE+5), en => gpio_out(PIN_BASE+7), drive => drive_r);
    mot_l: entity work.dc_motor generic map (SCALE => SCALE) port map (drive => drive_l, speed => speed_l);
    mot_r: entity work.dc_motor generic map (SCALE => SCALE) port map (drive => drive_r, speed => speed_r);

    speed_report: process(speed_l, speed_r)
    begin
        report "SPEED L=" & integer'image(speed_l) & " R=" & integer'image(speed_r) & " at " & time'image(now);
    end process;


    -- Virtual robot pose + trace log for the visualiser
    model0: entity work.robot_model generic map (SCALE => SCALE, GAIN => GAIN, ARENA_MM => ARENA_MM, TURN_GAIN => TURN_GAIN)
        port map (speed_l => speed_l, speed_r => speed_r, x_mm => x_mm, y_mm => y_mm, theta => theta);

    pose_log: process
        function fmt2(h : integer) return string is
            variable a : natural := abs(h);
            variable f : natural := a mod 100;
        begin
            if h < 0 then
                if f < 10 then return "-" & integer'image(a / 100) & ".0" & integer'image(f);
                else return "-" & integer'image(a / 100) & "." & integer'image(f); end if;
            else
                if f < 10 then return integer'image(a / 100) & ".0" & integer'image(f);
                else return integer'image(a / 100) & "." & integer'image(f); end if;
            end if;
        end function;
    begin
        wait for 100 us / SCALE;
        report "POSE t_us=" & integer'image(integer(real(now / 1 ns) * real(SCALE) / 1000.0)) &
               " x_cm=" & fmt2(integer(x_mm * 10.0)) &
               " y_cm=" & fmt2(integer(y_mm * 10.0)) &
               " th=" & integer'image(integer(theta * 1000.0)) &
               " L=" & integer'image(speed_l) & " R=" & integer'image(speed_r) &
               " d_cm=" & integer'image(distance_cm);
    end process;


    -- Sensor distance: random obstacles (RANDOM_OBS=1) or arena walls (ARENA_MM>0)
    wall_proc: process
        function fmt2(h : integer) return string is
            variable a : natural := abs(h);
            variable f : natural := a mod 100;
        begin
            if h < 0 then
                if f < 10 then return "-" & integer'image(a / 100) & ".0" & integer'image(f);
                else return "-" & integer'image(a / 100) & "." & integer'image(f); end if;
            else
                if f < 10 then return integer'image(a / 100) & ".0" & integer'image(f);
                else return integer'image(a / 100) & "." & integer'image(f); end if;
            end if;
        end function;
        type real_arr is array (0 to 5) of real;
        variable obx : real_arr := (others => 1.0e9);
        variable oby : real_arr := (others => 2.0e9);
        variable nobs : natural := 0;
        variable s1 : positive := SEED;
        variable s2 : positive := 99;
        variable u1, u2, c, sn, t, tmin, dx, dy, p, proj, dist, ahead, lat, d : real;
        variable di, slot : integer;
        constant RR : real := 160.0;
    begin
        wait for 100 us / SCALE;
        c := cos(theta);
        sn := sin(theta);
        tmin := 1.0e9;
        if RANDOM_OBS > 0 then
            for k in 0 to 5 loop
                dx := obx(k) - x_mm;
                dy := oby(k) - y_mm;
                proj := dx * c + dy * sn;
                p := abs(dx * sn - dy * c);
                if proj > 0.0 and p < RR then
                    dist := proj - sqrt(RR * RR - p * p);
                    if dist < tmin then tmin := dist; end if;
                end if;
            end loop;
            if tmin > 1500.0 and abs(speed_l - speed_r) < 100 then
                uniform(s1, s2, u1);
                uniform(s1, s2, u2);
                ahead := 700.0 + u1 * 600.0;
                lat := (u2 - 0.5) * 100.0;
                slot := nobs mod 6;
                obx(slot) := x_mm + ahead * c - lat * sn;
                oby(slot) := y_mm + ahead * sn + lat * c;
                nobs := nobs + 1;
                tmin := ahead - 160.0;
                report "OBS t_us=" & integer'image(integer(real(now / 1 ns) * real(SCALE) / 1000.0)) &
                       " slot=" & integer'image(slot) &
                       " x_cm=" & fmt2(integer(obx(slot) * 10.0)) &
                       " y_cm=" & fmt2(integer(oby(slot) * 10.0)) & " r_cm=10";
            end if;
        elsif ARENA_MM > 0 then
            if c > 1.0e-6 then
                t := (real(ARENA_MM) - x_mm) / c;
                if t < tmin then tmin := t; end if;
            elsif c < -1.0e-6 then
                t := (-real(ARENA_MM) - x_mm) / c;
                if t < tmin then tmin := t; end if;
            end if;
            if sn > 1.0e-6 then
                t := (real(ARENA_MM) - y_mm) / sn;
                if t < tmin then tmin := t; end if;
            elsif sn < -1.0e-6 then
                t := (-real(ARENA_MM) - y_mm) / sn;
                if t < tmin then tmin := t; end if;
            end if;
        end if;
        if RANDOM_OBS > 0 or ARENA_MM > 0 then
            d := tmin / 10.0;
            if d > 400.0 then
                di := 400;
            elsif d < 1.0 then
                di := 1;
            else
                di := integer(d);
            end if;
            distance_cm <= di;
        end if;
    end process;

end;
