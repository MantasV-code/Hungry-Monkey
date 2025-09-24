#include <stdlib.h>
#include <string.h>
#include "hungry_monkey.h"

// struct to store the monkey's position
struct monkey_state {
    int position; // column where the monkey is positioned
    int target; // target for the monkey to reach
};

struct monkey_action move_monkey(int field[][FIELD_WIDTH], void *monkey_state) {
    struct monkey_state *state;
    struct monkey_action action;

    // if function is called first time, create memory to store the monkeys position
    if (monkey_state == NULL) {
        state = malloc(sizeof(struct monkey_state));
        state->position = FIELD_WIDTH / 2; // set monkeys position in the middle
        state->target = -1; // -1, outside of columns, no target

    // else reuse the existing state
    } else {
        state = (struct monkey_state *)monkey_state;
    }

    int monkey_col = state->position; // get the monkeys current position
    int best_treat_col = -1; // no reachable treat found

    // loop through 10 rows above the monkey
    for (int rows_above_monkey = 1; rows_above_monkey <= 10; rows_above_monkey++) {
        int row = FIELD_HEIGHT - 1 - rows_above_monkey;

        // loop through all columns
        for (int col = 0; col < FIELD_WIDTH; col++) {

            // if a column has a treat, calculate the distance
            if (field[row][col] == TREAT_VAL) {
                int distance = col - monkey_col;
                if (distance < 0) distance = -distance;

                // check if the monkey can reach the treat
                if (distance <= rows_above_monkey) best_treat_col = col;
            } 
        }
        
        // if a closest treat was found, break
        if(best_treat_col != -1) break;
    }
    
    // if no treat is found to reach
    if (best_treat_col == -1 && state->target == -1) {

        // loop through top row and choose a target
        for (int col = 0; col < FIELD_WIDTH; col++) {
            if (field[0][col] == TREAT_VAL) {
                state->target = col;  // save target
                break;
            }
        }
    }

    // set move to forward
    int move = MOVE_FWD;
    
    // if closest treat was found
    if (best_treat_col != -1){
        // set move based on the position of the treat
        if (best_treat_col < monkey_col) move = MOVE_LEFT;
        else if (best_treat_col > monkey_col) move = MOVE_RIGHT;

        // clear the target
        state->target = -1;
    }
    // if target was found
    else if (state->target != -1) {
        if (state->target < monkey_col) move = MOVE_LEFT;
        else if (state->target > monkey_col) move = MOVE_RIGHT;
    }

    // Update the monkey's position in memory
    state->position += move;

    // if monkey reached target clear target
    if (state->position == state->target) {
        state->target = -1;
    }

    // make sure the monkey does not go out of bounds
    if (state->position < 0) state->position = 0;
    if (state->position >= FIELD_WIDTH) state->position = FIELD_WIDTH - 1;

    action.move = move; // set the monkeys move
    action.state = state; // save the updated position

    return action;
}
