using namespace vex;

extern brain Brain;

//To set up a motor called LeftFront here, you'd use
//extern motor LeftFront;

//Add your devices below, and don't forget to do the same in robot-config.cpp:

extern motor RightFront;
extern motor LeftFront;
extern motor RightBack;
extern motor LeftBack;

extern motor RElevate1;
extern motor RElevate2;
extern motor LElevate1;
extern motor LElevate2;

extern motor Claw1;
extern motor ClawSmallSpin;
extern motor ClawBigSpin;

extern inertial Inertial1;
extern controller Controller1;
void  vexcodeInit( void );