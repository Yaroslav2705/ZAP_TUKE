#include <superkarel.h>
//proverka
int main(){
turn_on("task-1.kw");
set_step_delay(100);
void(turn_right()){
    turn_left();
    turn_left();
    turn_left();
}
void (turn_around()){
    turn_left();
    turn_left();
}
while(not_facing_north()){
    turn_left();
}
bool top(){
    if(front_is_blocked()){
        return true;
    }
    return false;
}
bool right(){
    if(right_is_blocked()){
        return true;
    }
    return false;
}
bool left(){
    if(left_is_blocked()){
        return true;
    }
    return false;
}
bool down(){
    turn_left();
    if(left_is_blocked()){
        return true;
    }
    turn_right();
    return false;
}
if(top()){
    turn_left();
}else if(left()){
    turn_left();
    turn_left();
}else if(down()){
    turn_right();
}
while(front_is_clear()){
    put_beeper();
    step();
}
turn_left();
while(front_is_clear()){
    put_beeper();
    step();
}
turn_left();
while(front_is_clear()){
    put_beeper();
    step();
}
turn_left();
while(front_is_clear()){
    put_beeper();
    step();
}
turn_left();
while(no_beepers_present()){
    put_beeper();
    step();
}
if(right()){
    turn_left();
}else if(top()){
    turn_around();
}else if(left()){
    turn_right();
}
put_beeper();
step();
if(right_is_clear()){
    turn_right();
    step();
}
bool window_check(){
    pick_beeper();
    if(no_beepers_present()){
        put_beeper();
        put_beeper();
        turn_around();
        step();
        if(right_is_clear()){
            turn_right();
            step();
        }
        return true;
    }else{
        return false;
    }
}
while (right_is_blocked() &&no_beepers_present()) {
    if (front_is_clear()) {
        step();
    }
    if(right_is_clear() &&no_beepers_present()) {
        turn_right ();
        step();
    }
    if (right_is_blocked() &&front_is_blocked() &&no_beepers_present()) {
        turn_left();
    }
    if (right_is_clear() &&no_beepers_present()) {
        turn_right();
        step();
    }
    if (right_is_blocked() &&front_is_blocked() &&left_is_blocked() &&no_beepers_present ()) {
        turn_around();
    }
    if (right_is_clear() &&no_beepers_present()) {
        turn_right();
    }
    if(beepers_present()){
        window_check();
    }
}
turn_left();
while(beepers_present()){
    if(front_is_clear()){
    pick_beeper();
    if(beepers_present()){
        pick_beeper();
        turn_left();
        step();
        put_beeper();
        turn_around();
        step();
        turn_left();
    }
    step();
    }else{
        turn_left();
    }
}
turn_left();
step();
while(not_facing_east()){
    turn_left();
}

turn_off();
return 0;
}
