#include "vex.h"

using namespace vex;
using signature = vision::signature;
using code = vision::code;

// A global instance of brain used for printing to the V5 Brain screen.
brain  Brain;

//The motor constructor takes motors as (port, ratio, reversed), so for example
//motor LeftFront = motor(PORT1, ratio6_1, false);
motor LeftFront = motor(PORT19, ratio6_1, false); //W
motor LeftBack  = motor(PORT9, ratio6_1, false); //0.3W
motor RightFront = motor(PORT14, ratio6_1, true);//0.9W
motor RightBack  = motor(PORT11, ratio6_1, true); //0.1W
motor RightDR4B = motor(PORT13, ratio18_1, true);
motor LeftDR4B  = motor(PORT20, ratio18_1, false);// 2:1
motor_group lift(LeftDR4B, RightDR4B);
motor RightToggle = motor(PORT1, ratio6_1, true);
motor LeftToggle = motor(PORT10, ratio6_1, true);



//motor RightClaw = motor(PORT10, ratio6_1, true);
//motor LeftClaw  = motor(PORT1, ratio6_1, true);
//>>>>>>> 40cf48d12c1201876049a575bb4192f6c9d7b332
//Add your devices below, and don't forget to do the same in robot-config.h:
controller Controller1 = controller(primary);
vex::digital_out Pneumatic1 = vex::digital_out(Brain.ThreeWirePort.A);
//vex::digital_out Pneumatic2 = vex::digital_out(Brain.ThreeWirePort.B);
void vexcodeInit( void ) {
  // nothing to initialize
}