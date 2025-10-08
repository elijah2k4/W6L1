#ifndef MOTOR_ENCODER_H
#define MOTOR_ENCODER_H
#endif

#include <Arduino.h>
#include <P1AM.h>

class MotorEncoder {
    private: 
        int modInput;
        int modOutput; 
        int pinCW;
        int pinCCW;
        int pinEncoder;
        int pulseCount;
        bool prevState;
        int dir;

    public: 
        MotorEncoder(int mInput, int mOutput, int pCW, int pCCW, int pE): modInput(mInput), modOutput(mOutput),pinCW(pCW), pinCCW(pCCW), pinEncoder(pE), pulseCount(0), prevState(false), dir(1) {;}
        
        void begin(){
            // instance = this; 
        }

        void moveCW(){
            P1.writeDiscrete(true, modOutput, pinCW);
            P1.writeDiscrete(false, modOutput, pinCCW);
            dir = -1;
        }
        
        void moveCCW(){
            P1.writeDiscrete(true, modOutput, pinCCW);
            P1.writeDiscrete(false, modOutput, pinCW);
            dir = 1;
        }

        void Stop(){
            P1.writeDiscrete(false, modOutput, pinCW); 
            P1.writeDiscrete(false, modOutput, pinCCW); 
        }

        void updatePulse(){
            bool currentState = P1.readDiscrete(modInput, pinEncoder);
            if (currentState && !prevState){
                pulseCount += dir;
            }
            prevState = currentState;
        }

        void ZeroPulse(){
            pulseCount = 0;
        }

        bool MoveTo(int targetPos){
            if (pulseCount < targetPos){ 
                moveCW();
            }
            else if (pulseCount > targetPos){
                moveCCW();
            }
            else {
                Stop();
                return true; 
            }
        }

};