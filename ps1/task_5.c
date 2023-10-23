#include <superkarel.h>


void turn_around();
void turn_right();
void beeper_pro();
void turn_go();
void lets_go();
void check();
void oleg();

int main(){
    turn_on("task_5.kw");
    set_step_delay(100);
    
    while(!facing_east()){turn_left();}

    while(front_is_clear()){
        step();}

   if(left_is_clear()){ turn_left();}
   else{turn_around();}
    

    while(front_is_clear()){
            step();
            if(!beepers_present()){
                turn_around();
                step();
                turn_around();
                put_beeper();
                step();}
             else{
                 turn_around();
                  while(front_is_clear()){
                        step();
                       if(beepers_present()){ pick_beeper();}}
                        turn_around();
                        if(!beepers_present()){put_beeper();}
                  while(front_is_clear()){
                        step();
                        if(beepers_present()){pick_beeper();}}
                        turn_around();
                        if(!beepers_present()){put_beeper();}
                        break;}
             if(front_is_blocked()){
                turn_left();}}

           step();
           while(!beepers_present()){
                    oleg();}
                    turn_around();
                    step();
                    turn_right();
                    step();

           while(!beepers_present()){
                  oleg();}

                  turn_around();
                  step();
                  put_beeper();
                  while(front_is_clear()){
                        step();
                        if(beepers_present()){
                            pick_beeper();}}

                   turn_around();
                   put_beeper();

                   while(front_is_clear()){
                         step();
                            if(beepers_present()){
                                pick_beeper();}}
                       turn_around();
                       put_beeper();
                       step();

                       while(!beepers_present()){
                                step();
                                if(beepers_present()){
                                    pick_beeper();
                                    while(!facing_north()){
                                        turn_left();}
                                        break;}}
                                    

                
    



    turn_off();

    return 0;
    }


void oleg(){
        while(!beepers_present()){
                step();}
                turn_around();
                step();
                if(!beepers_present()){
                    put_beeper();}
                step();}
                    





void turn_around(){
        turn_left();
        turn_left();}


void check(){
     if(beepers_present()){
        turn_left();
        turn_left();
        step();
        if(!beepers_present()){
            put_beeper();}
        while(front_is_clear()){
            step();}}}


void lets_go(){
     
     if(facing_west()){
        turn_left();
        step();
        if(!beepers_present()){
        put_beeper();}
        if(front_is_clear()){
           step();}}
            check();
           }

        


        


void turn_go(){


        if(facing_east()){
        turn_right();
        step();
        if(!beepers_present()){
        put_beeper();}
        if(left_is_blocked()){
            turn_right();
            while(front_is_clear()){
                step();}}}

        else{
        if(facing_west()){
        turn_left();
        step();
        if(!beepers_present()){
        put_beeper();}
        if(right_is_blocked()){
                turn_left();
                while(front_is_clear()){
                step();}}}}}


void beeper_pro(){
     if(!beepers_present()){
        if(left_is_blocked()){
            put_beeper();}
        else{if(right_is_blocked()){
                put_beeper();}}}}


void turn_right(){
     set_step_delay(0);
     turn_left();
     turn_left();
     set_step_delay(100);
     turn_left();
     }
