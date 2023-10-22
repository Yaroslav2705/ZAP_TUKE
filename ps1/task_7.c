#include <superkarel.h>

void turn_right();
void turn_around();
void check_beeper();
void check_oleh();
bool kolya();

int main(){
    turn_on("task_7.kw");
    set_step_delay(100);

    while(front_is_clear()){
        if(left_is_clear()){
            put_beeper();
            step();}
         else{step();}}

         if(front_is_blocked()){
            turn_around();}
            if(right_is_clear()){
                if(!beepers_present()){
                    put_beeper();}}

    while(front_is_clear()){
          while(!facing_west()){turn_left();}
          while(front_is_clear()){
                step();}
            if(front_is_blocked()){
                turn_around();}
       
     check_beeper();

   if(beepers_present()){ check_oleh();}
}
    turn_off();

    return 0;

    }

void check_oleh(){
        
        pick_beeper();
        turn_left();
        step();
        put_beeper();
        put_beeper();
        step();

        while(!beepers_present()){
            if(front_is_clear() && right_is_blocked()){
                step();}

            else if(right_is_clear()){
                    turn_right();
                    step();}

            else {turn_left();}}
            
         if(kolya()){
            if(front_is_blocked()){
                pick_beeper();
                turn_around();
                step();
                put_beeper();
                step();

             while(!beepers_present()){
                    if(front_is_clear() && left_is_blocked()){
                        step();}

                    else if(left_is_clear()){
                            turn_left();
                            step();}

                    else {turn_right();}}
                    
               pick_beeper();
               step();
               turn_left();



                    }

          else if(front_is_clear()){
                    turn_around();
                    step();
                    while(!beepers_present()){
                        if(front_is_clear() && left_is_blocked()){
                            step();}

                         else if(left_is_clear()){
                                 turn_left();
                                 step();
                                 }
            
            else{turn_right();}}
            


            pick_beeper();
            step();
            turn_left();}


                    }

            else{ pick_beeper();
                  pick_beeper();
                  step();
                  turn_left();}

        }

bool kolya(){
        if(beepers_present()){
            pick_beeper();}
        if(beepers_present()){
            put_beeper();
            return false;}

        else if(!beepers_present()){
                put_beeper();
                return true;}


         return false;}
             






void check_beeper(){
    if(front_is_clear()){
        while(!beepers_present()  &&  front_is_clear()){step();}}}



void turn_right(){
     set_step_delay(0);
     turn_left();
     turn_left();
     set_step_delay(100);
     turn_left();
     }

void turn_around(){
     set_step_delay(0);
     turn_left();
     set_step_delay(100);
     turn_left();}
