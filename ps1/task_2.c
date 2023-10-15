#include <superkarel.h>

void turn_right();

int main(){
    turn_on("task_2.kw");

    set_step_delay(100);

   

    while (no_beepers_present()){
           if (front_is_clear()){
                step();}
              else { turn_left();
               
               }}
          

   
    
    if (beepers_present()){
    pick_beeper();}
    
    turn_left();
    turn_left();
    step();

              
    while (no_beepers_present()){
           if (front_is_clear()){
               step();}
               else { turn_right();}
           if(right_is_blocked()){
           if(front_is_blocked()){
              break;}}}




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

