-- Behavioural DC motor model: speed ramps toward drive*1000 (simulation only)
-- SCALE divides the update period (1 = 20 units per 100 us).
library ieee;
use ieee.std_logic_1164.all;

entity dc_motor is
    generic (SCALE : positive := 1);
    port (
        drive : in  integer;
        -- -1000..+1000 (thousandths of full speed)
        speed : out integer := 0
    );
end entity dc_motor;

architecture behave of dc_motor is
begin
    process
        variable s : integer := 0;
        variable target : integer;
    begin
        wait for 100 us / SCALE;
        target := drive * 1000;
        if s < target then
            s := s + 20;
            if s > target then s := target; end if;
        elsif s > target then
            s := s - 20;
            if s < target then s := target; end if;
        end if;
        speed <= s;
    end process;
end architecture behave;
