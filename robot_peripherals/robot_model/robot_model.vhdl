-- Differential-drive robot pose model (simulation only)
-- Optional square arena: walls at x=+/-ARENA_MM and y=+/-ARENA_MM (0 = none)
library ieee;
use ieee.math_real.all;

entity robot_model is
    generic (SCALE : positive := 1; GAIN : positive := 1;
             ARENA_MM : integer := 0; TURN_GAIN : positive := 1);
    port (
        speed_l : in  integer;   -- -1000..1000
        speed_r : in  integer;
        x_mm    : out real := 0.0;
        y_mm    : out real := 0.0;
        theta   : out real := 0.0   -- radians, CCW positive
    );
end entity robot_model;

architecture behave of robot_model is
    constant VMAX  : real := 300.0;   -- mm/s at speed 1000
    constant WHEEL : real := 100.0;   -- mm between wheels
    constant DT    : real := 0.0001;  -- robot seconds per step
    constant LIM   : real := real(ARENA_MM) - 50.0;
begin
    process
        variable x, y, th, vl, vr, v, w : real := 0.0;
    begin
        wait for 100 us / SCALE;
        vl := real(speed_l) / 1000.0 * VMAX;
        vr := real(speed_r) / 1000.0 * VMAX;
        v  := (vl + vr) / 2.0 * real(GAIN);
        w  := (vr - vl) / WHEEL * real(TURN_GAIN);
        x  := x + v * cos(th) * DT;
        y  := y + v * sin(th) * DT;
        th := th + w * DT;
        if ARENA_MM > 0 then
            if x > LIM then x := LIM; elsif x < -LIM then x := -LIM; end if;
            if y > LIM then y := LIM; elsif y < -LIM then y := -LIM; end if;
        end if;
        x_mm <= x;
        y_mm <= y;
        theta <= th;
    end process;
end architecture behave;
