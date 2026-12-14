using namespace vex;

extern brain Brain;
extern controller Controller1;
extern motor LeftFront, LeftBack, RightFront, RightBack;
//extern motor RightTop, LeftTop;
//extern motor RightClaw, LeftClaw;
extern motor RightDR4B;
extern motor LeftDR4B;
extern motor_group lift;
extern motor RightToggle;
extern motor LeftToggle;

extern vex::digital_out Pneumatic1;

//To set up a motor called LeftFront here, you'd use
//extern motor LeftFront;

//Add your devices below, and don't forget to do the same in robot-config.cpp:



void  vexcodeInit( void );