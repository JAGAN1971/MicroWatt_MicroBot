-- Behavioural model of an HC-SR04 ultrasonic sensor (simulation only)
library ieee;
use ieee.std_logic_1164.all;

entity hcsr04 is
    port (
        trig        : in  std_ulogic;
        echo        : out std_ulogic := '0';
        -- 1..400 = obstacle distance in cm
        -- > 400  = nothing in range (38 ms echo)
        -- <= 0   = sensor silent (no echo at all)
        distance_cm : in  integer
    );
end entity hcsr04;

architecture behave of hcsr04 is
begin
    process
        variable t_rise : time;
    begin
        wait until rising_edge(trig);
        t_rise := now;
        wait until falling_edge(trig);
        if (now - t_rise) >= 10 us then
            wait for 200 us;
            if distance_cm > 400 then
                echo <= '1';
                wait for 38 ms;
                echo <= '0';
            elsif distance_cm > 0 then
                echo <= '1';
                wait for distance_cm * 58 us;
                echo <= '0';
            end if;
        end if;
    end process;
end architecture behave;
