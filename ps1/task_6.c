#include <superkarel.h>

void turn_right();
void around();

int main(){
    turn_on("task_6.kw");
    set_step_delay(100);

    while(front_is_clear()){step();
         if(beepers_present()){
        pick_beeper();
        while(!facing_north()){
           turn_left();}}
            if(beepers_present()){
              pick_beeper();
               while(!facing_west()){
                  turn_left();}}
                    if(beepers_present()){
                       pick_beeper();
                         while(!facing_south()){
                            turn_left();}}
                              if(beepers_present()){
                                  pick_beeper();
                                     while(!facing_east()){
                                        turn_left();}}
                                       if(beepers_present()){
                                             pick_beeper();
                                               break;
                                             }}
 
        turn_off();

        return 0;

        }
                                       
                                          
        
void turn_right(){
     set_step_delay(0);
     turn_left();
     turn_left();
     set_step_delay(100);
     turn_left();}
