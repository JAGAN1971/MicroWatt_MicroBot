library ieee;
use ieee.std_logic_1164.all;

entity hcsr04_tb is
end entity;

architecture t of hcsr04_tb is
    signal trig : std_ulogic := '0';
    signal echo : std_ulogic;
    signal dist : integer := 10;
    signal t_rise : time := 0 ns;
begin
    dut: entity work.hcsr04 port map (trig => trig, echo => echo, distance_cm => dist);

    mon: process(echo)
    begin
        if rising_edge(echo) then
            t_rise <= now;
        elsif falling_edge(echo) then
            report "dist=" & integer'image(dist) & " echo_width=" & time'image(now - t_rise);
        end if;
    end process;

    process
        type int_arr is array (natural range <>) of integer;
        constant tests : int_arr := (10, 30, 300, 450, 0, -5);
    begin
        for i in tests'range loop
            dist <= tests(i);
            wait for 1 us;
            trig <= '1'; wait for 12 us; trig <= '0';
            wait for 60 ms;
            if tests(i) <= 0 then
                report "dist=" & integer'image(tests(i)) & " (no echo expected)";
            end if;
        end loop;
        report "HCSR04 TB DONE";
        wait;
    end process;
end architecture;
