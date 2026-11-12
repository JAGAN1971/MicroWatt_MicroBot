library ieee;
use ieee.std_logic_1164.all;

entity hbridge_tb is
end entity;

architecture t of hbridge_tb is
    signal in1, in2, en : std_ulogic := '0';
    signal drive : integer;
begin
    dut: entity work.hbridge port map (in1 => in1, in2 => in2, en => en, drive => drive);

    process
        type bits3 is array (0 to 7) of std_ulogic_vector(2 downto 0);
        constant combos : bits3 := ("000","001","010","011","100","101","110","111");
    begin
        for i in combos'range loop
            en  <= combos(i)(2);
            in1 <= combos(i)(1);
            in2 <= combos(i)(0);
            wait for 10 ns;
            report "en=" & std_ulogic'image(combos(i)(2)) &
                   " in1=" & std_ulogic'image(combos(i)(1)) &
                   " in2=" & std_ulogic'image(combos(i)(0)) &
                   " drive=" & integer'image(drive);
        end loop;
        report "HBRIDGE TB DONE";
        wait;
    end process;
end architecture;
