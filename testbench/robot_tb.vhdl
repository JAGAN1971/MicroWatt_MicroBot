library ieee;
use ieee.std_logic_1164.all;

library work;

entity robot_tb is
end robot_tb;

architecture behave of robot_tb is
    signal clk, rst : std_logic;
    constant clk_period : time := 10 ns;

    signal gpio_out : std_ulogic_vector(31 downto 0);
    signal gpio_dir : std_ulogic_vector(31 downto 0);
    signal gpio_in  : std_ulogic_vector(31 downto 0) := (others => '0');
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

end;
