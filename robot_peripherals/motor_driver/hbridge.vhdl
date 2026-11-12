-- Behavioural model of one H-bridge channel (simulation only)
library ieee;
use ieee.std_logic_1164.all;

entity hbridge is
    port (
        in1   : in  std_ulogic;
        in2   : in  std_ulogic;
        en    : in  std_ulogic;
        -- +1 forward, -1 reverse, 0 stopped
        drive : out integer := 0
    );
end entity hbridge;

architecture behave of hbridge is
begin
    process (in1, in2, en)
    begin
        if en = '1' and in1 = '1' and in2 = '0' then
            drive <= 1;
        elsif en = '1' and in1 = '0' and in2 = '1' then
            drive <= -1;
        else
            drive <= 0;
        end if;
    end process;
end architecture behave;
