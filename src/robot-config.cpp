#include "vex.h"

using namespace vex;
using signature = vision::signature;
using code = vision::code;

// A global instance of brain used for printing to the V5 Brain screen.
brain  Brain;

//The motor constructor takes motors as (port, ratio, reversed), so for example
//motor LeftFront = motor(PORT1, ratio18_1, false);

//Add your devices below, and don't forget to do the same in robot-config.h:

motor RightFront = motor(PORT1, ratio18_1, true); // connected in port20, 
motor LeftFront = motor(PORT4, ratio18_1, false);
motor RightBack = motor(PORT2, ratio18_1, true); 
motor LeftBack = motor(PORT5, ratio18_1, false);

motor RElevate1 = motor(PORT14, ratio18_1, false);
motor RElevate2 = motor(PORT15, ratio18_1, true);
motor LElevate1 = motor(PORT18, ratio18_1, true);
motor LElevate2 = motor(PORT17, ratio18_1, false);
//     L2      R2
//     L1      R1

motor Claw1 = motor(PORT10, ratio18_1, true);
motor ClawSmallSpin = motor(PORT11, ratio18_1, false);
motor ClawBigSpin = motor(PORT12, ratio18_1, true);
digital_out LClawPiston = digital_out(Brain.ThreeWirePort.G);
digital_out RClawPiston = digital_out(Brain.ThreeWirePort.H);

inertial Inertial1 = inertial(PORT9);
controller Controller1 = controller();
void  vexcodeInit( void );