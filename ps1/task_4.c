#include <superkarel.h>

void turn_right();
void do_it();
void beeper_start();
void around();
void come_back();
void true_road();
void go_up();
void turn_road();
void do_it_next();

int main(){
    turn_on("task_4.kw");
    
    set_step_delay(100);

    if(!facing_north()){
        turn_left();}

        while(left_is_blocked()){

        if(front_is_clear()){
            step();}
        else{do_it();}

        if(beepers_present()){
           come_back();}}


    while(front_is_clear()){
          go_up();
          while(!facing_north()){true_road();}

          while(front_is_blocked()){
            if(left_is_blocked()){
                if(right_is_clear()){
                   do_it();}}

            if(front_is_blocked()){
                if(left_is_blocked()){
                    if(right_is_blocked()){
            around();
            step();
            turn_left();
            step();
            turn_right();}}}

            if(front_is_blocked()){
            if(right_is_blocked()){
                if(left_is_clear()){
                    do_it_next();}}}

             if(front_is_blocked()){
             if(facing_north()){
                if(left_is_clear()){
                    if(right_is_clear()){
                        do_it();}}}}


           

            }
            while(!facing_north()){true_road();}
               while(right_is_blocked()){
                if(front_is_clear()){
                    step();}
                if(beepers_present()){
                    come_back();}
                if(front_is_blocked()){
                    if(right_is_blocked()){around();}

                   while(front_is_clear()){step();}
                            turn_left();
                            break;}}}
          

    turn_off();

    return 0;

    }

void turn_road(){
if(front_is_blocked()){
around();
while(front_is_clear()){
step();}
do_it();}}

void go_up(){
     
     if(front_is_clear()){
      step();}

      if(beepers_present()){
         come_back();}}



void turn_right(){
     set_step_delay(0);
     around();
     set_step_delay(100);
     turn_left();
     }

void do_it(){
     turn_right();
     step();
     if(left_is_clear()){
     turn_left();
     step();
     around();}
     else{turn_right();}}
     

void do_it_next(){
     around();
     step();
     turn_left();
     step();
     turn_right();
}



void beeper_start(){
     if(!facing_east()){
        put_beeper();}}

void come_back(){
    if(facing_north()){
     around();
     while(front_is_clear()){
        step();
        if(!beepers_present()){
           beeper_start();}
        }
     around();
     while(front_is_clear()){
        step();
        if(!beepers_present()){
        beeper_start();}
        
        }}
        }
        


void around(){
      turn_left();
      turn_left();}

void true_road(){
         if(front_is_clear()){
           step();}
           else{
              around();}}
         
