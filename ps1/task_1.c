#include <superkarel.h>

void jump_over();
void turn_right();
void come_back();

int main(){
    turn_on("task_1.kw");

    set_step_delay(100);
    
    put_beeper();
    if(front_is_clear()){
           step();}
    else{turn_left();
        while(right_is_blocked()){ step();}
        turn_right();
        step();
        if(front_is_clear() && right_is_blocked()){
            step();}
        turn_right();
        while(front_is_clear()){step();}
        turn_left();
       
        
        }
    

   

    while(!beepers_present()){
        if(front_is_blocked()){jump_over();}
        else {step();}}


    if(beepers_present()){pick_beeper();}
    turn_left();
    turn_left();

    while(!beepers_present()){
        if(front_is_blocked()){
        come_back();}
        else {step();}}

    if(beepers_present()){pick_beeper();}

        turn_off();

        return 0;
        }
 

void come_back(){
        turn_right();
        while(left_is_blocked()){
        step();
        }
        turn_left();
        do{step();}
        while(left_is_blocked());
        turn_left();
        while(front_is_clear()){
        step();}
        turn_right();}

void jump_over(){
        turn_left();
        while(right_is_blocked()){
        step();
        }
        turn_right();
        do{step();}
        while(right_is_blocked());
        turn_right();
        while(front_is_clear()){
        step();}
        turn_left();}

void turn_right(){
    turn_left();
    turn_left();
    turn_left();}
