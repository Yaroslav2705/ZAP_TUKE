#include <superkarel.h>

void turn_right();
void step_pro();
void check();

int main(){
    turn_on("task_3.kw");
    
    set_step_delay(100);
    
    while(!facing_east()){
           turn_left();}

    while(front_is_clear()){step();
            if(beepers_present()){
                pick_beeper();}
            if(front_is_blocked()){
               turn_left();
               turn_left();}
            if(!beepers_present()){
                if(right_is_blocked()){
                  put_beeper();
                 
                  if(!beepers_in_bag()){ 
                  step();
                  step_pro();
                 break;}}
            }}

     while(front_is_clear()){step();
            if(beepers_present()){
                pick_beeper();}
            
            if(front_is_blocked()){
            if(beepers_in_bag()){
                turn_left();
                turn_left();}

            else{step_pro();}
                
                }
                
               if(beepers_in_bag()){ check();
             }}

      if(front_is_blocked()){
            turn_left();
            turn_left();
            while(front_is_clear()){step();}
            turn_right();
            step();
            turn_right();
            while(front_is_clear()){
                    step();}
            turn_left();
            turn_left();
            while(!beepers_present()){
                step();}
            turn_right();
            while(front_is_clear()){ 
                    step();}
            turn_left();
            while(front_is_clear()){
                step();}
            while(front_is_blocked()){
            turn_left();
            turn_left();
            break;}}



    turn_off();

    return 0;
    }

void turn_right(){
     set_step_delay(0);
     turn_left();
     turn_left();
     set_step_delay(100);
     turn_left();
     }

void step_pro(){
     if(facing_west()){
        turn_left();
        if(front_is_clear()){
       
        step();
        turn_left();
        }
else{turn_right();
     while(front_is_clear()){step();}
     turn_left();
     turn_left();
     while(front_is_clear()){step();}
}        }}

void check(){
           if(facing_west()){ if(!beepers_present()){
                turn_right();
                step();
                if(beepers_present()){
                    turn_left();
                    turn_left();
                    step();
                    turn_right();
                    put_beeper();}

                 else{turn_left();
                      turn_left();
                      step();
                      turn_right();}}}}
