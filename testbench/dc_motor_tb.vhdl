entity dc_motor_tb is
end entity;

architecture t of dc_motor_tb is
    signal drive : integer := 0;
    signal speed : integer;
begin
    dut: entity work.dc_motor port map (drive => drive, speed => speed);

    process
    begin
        drive <= 1;
        wait for 2 ms;
        report "after 2 ms forward: speed=" & integer'image(speed);
        wait for 4 ms;
        report "after 6 ms forward: speed=" & integer'image(speed);
        drive <= -1;
        wait for 10 ms;
        report "after 10 ms reverse: speed=" & integer'image(speed);
        wait for 40 ms;
        report "after 50 ms reverse: speed=" & integer'image(speed);
        drive <= 0;
        wait for 60 ms;
        report "after 60 ms stop: speed=" & integer'image(speed);
        report "DC MOTOR TB DONE";
        wait;
    end process;
end architecture;
