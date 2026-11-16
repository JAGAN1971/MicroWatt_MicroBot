entity robot_arena_tb is
end entity;

architecture t of robot_arena_tb is
    signal sl, sr : integer := 0;
    signal x, y, th : real;
begin
    dut: entity work.robot_model generic map (ARENA_MM => 200) port map (speed_l => sl, speed_r => sr, x_mm => x, y_mm => y, theta => th);

    process
        procedure show(name : string) is
        begin
            report name & " x=" & integer'image(integer(x * 10.0)) &
                   " y=" & integer'image(integer(y * 10.0)) &
                   " heading=" & integer'image(integer(th * 1800.0 / 3.14159265)) & " (tenths mm, tenths deg)";
        end procedure;
    begin
        sl <= 1000; sr <= 1000;
        wait for 1 sec;
        show("forward 1 s");
        sl <= -1000; sr <= 1000;
        wait for 261800 us;
        show("spin 0.2618 s");
        sl <= 1000; sr <= 1000;
        wait for 1 sec;
        show("forward 1 s");
        report "ROBOT MODEL TB DONE";
        wait;
    end process;
end architecture;
