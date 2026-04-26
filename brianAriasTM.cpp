//
//  brianAriasTM.cpp
//  Turing Machine Simulator
//
// 
//

#include <iostream>
#include <string.h>
#include <vector>
#include <fstream>
#include <cstdlib>
#include <stdio.h>
#include <limits.h>

using namespace std;

class tum_tape {
    
public:
    
    //this will be the tape
    vector<char> tape;
    
    //this is the read write head and its components. All will be internal to this class
    int r_w_pos = 1;
    char move_in_direction = 'R';
    char current_symbol;
    
    char current_state = '0'; // current state
    
    vector<vector<char>> instructions_2; //avoiding confusion with the variable in the file parser class
    
    //this outputs the contents of the tape, lets see if it can follow instructions
    
    //helper functions
    
    void output_contents() {
        
        for (int i = 0; i < tape.size(); i++) {
            
            if (i == r_w_pos) {
                cout << '[' << current_state << ']';
                
                
            }
            
            cout << tape[i];
            
           
            
            
        }
        
        cout << endl;
        
    }
    
    //move the direction of the r/w head
    void move_tape_in_direction(char & direction, int input_size = 100) {
        
        //r/w head does not move out of bounds. Need to figure out the input size thing
        if (direction == 'L' && r_w_pos > 0) {
            r_w_pos--;
        }
        else if(direction == 'R' && r_w_pos < input_size) {
            r_w_pos++;
        }
    }
    
    //make sure the state and symbol pair exist
    bool check_valid_transition(char current_state, char current_symbol) {
        
        for (int i = 0; i < instructions_2.size(); i++) {
            if (instructions_2[i][0] == current_state && instructions_2[i][1] == current_symbol) {
                return true;
            }
        }
        
        return false;
        
    }
    
    
    //part 1
    //Need to look at the first two items of an instruction tuple
    void verify_state_and_symbol(char & what_state, char & current_tape_symbol, char & new_rw_head_direction) {
        
        //look through the container
        
        //this will keep looping until the final state is reached or a string is rejected.
        
        int external_counter = 0;
        
        //this will cover most inputs
        for (int i = 0; i < INT_MAX; i++) {
            
            external_counter++;
            
            if (!check_valid_transition(what_state, current_tape_symbol)) {
                cout << "string rejected: no transition found" << endl;
                break;
            } //that fixes the looping problem I hope. Also checks for valid transitions.
            
            //this covers the case where it loops and the case where there is no transition function
            if (external_counter == INT_MAX) {
                
                //external_counter = 0;
                cout << "string rejected: no transition found" << endl;
                break;
            }  //prevent looping
            
            if (i == instructions_2.size()) {
                i = 0; //if it gets to this condition that means it messed up
            }
            
            //  cout << what_state;
            // cout << current_tape_symbol;
            
            //if the string is not accepted there will be a state and symbol pair that is not in the vector of instructions
            if (instructions_2[i][0] == what_state && instructions_2[i][1] == current_tape_symbol) {
                
                //the correct input and state have been found, now do something
                if (change_state(instructions_2[i][2], instructions_2[i][3], instructions_2[i][4]))
                    break; //if it reaches a final state there is no need to continue
                
                
            } else {
                
                // cout << "looping";
                
                if(i == instructions_2.size() - 1) //we have reached the end, start over and keep looking for transitions
                    i = -1;
                
            }
        }
        
    }
    
    //part 2
    //this is the second part of the process that interperts the instructions. First need to make sure that it is in the correct state
    bool change_state(char & to_state, char & symbol, char & direction) {
        
        //change the state
        current_state = to_state;
        //   cout << to_state << "\n";
        
        //this should be checked before any move is made. If final state return true to end the loop
        if (to_state == 'f') {
         //   cout << '[' << current_state << ']';
            output_contents();
            cout << "string accepted" << endl;
            return true;
        }
        
        // cout << r_w_pos;
        //change the tape symbol
        tape[r_w_pos] = symbol;
        
        if (direction == 'R' && r_w_pos < tape.size()-1) {
            current_symbol = tape[r_w_pos + 1];
        } else if (direction == 'L' && r_w_pos > 0) {
            current_symbol = tape[r_w_pos - 1];
        } //this is highly dependent on the direction that the tape is moving in
        
        //   cout << symbol << "\n";
        
        //change direction
        move_in_direction = direction;
        //  cout << move_in_direction << "\n";
        
        //this is a good place to output the sequence IDs
       // cout << '[' << current_state << ']';
        output_contents();
        
        move_tape_in_direction(move_in_direction, tape.size() - 1);
        
        return false;
        
    }
    
};

class file_parser {
    
public:
    
    string instruction_line; //string that will hold each line in the file
    
    vector<char> tape_builder; //vector that gets the instruction from ifstream
    
    vector<vector<char>> instructions;//vector that will collect the required characters
    
    bool read_input(string in_file) {
        
        ifstream input_file;
        
        input_file.open(in_file);
        
        if (input_file.is_open()) {
            //read stuff
            
            while (!input_file.eof()) {
                
                getline(input_file, instruction_line);
                
                //have a vector here that collects all of the characters. Grab them one by one and the minute it sees a forward slash it should rejct it and go onto the next line
                
                for (int i = 0; i < instruction_line.size(); i++) {
                    //reject any comments and blank lines
                    if (instruction_line[i] == '/' || instruction_line.empty()) {
                        break;
                    }
                    
                    else if(instruction_line[i] == ' ') {
                        continue;
                    }
                    
                    tape_builder.push_back(instruction_line[i]); //once the size reaches 5. we have a tuple
                    
                    //   cout << instruction_line[i] << " ";
                    
                    if (tape_builder.size() == 5) {
                        instructions.push_back(tape_builder);
                        
                        /*
                         for (int k = 0; k < 5; k++) {
                         cout << tape_builder[k];
                         } */
                        
                        // cout << endl;
                        
                        for (int j = 0; j < 5; j++) {
                            
                            tape_builder.pop_back();
                        }  //reset for the next tuple
                        
                        
                    }
                    
                }
                
            }
            
            
        }
        
        else {
            cout << "could not open file" << endl;
            return false; //return false. User needs to try again.
        }
        
        return true;
        
    }
};


int main(int argc, const char * argv[]) {
    
    //parsing file and loading instructions
    
    string input_file_name;
    
    //make sure file is valid
    
    file_parser builder = file_parser();
    
    bool valid_file = false;
    
    while (!valid_file) {
        
        cout << "Enter an input file name or path ";
        
        cin >> input_file_name;
        
        cout << endl;
        
        valid_file = builder.read_input(input_file_name);
    }
    
    //representation of the tape
    tum_tape tm_tape = tum_tape();
    //load instructions onto machine
    tm_tape.instructions_2 = builder.instructions;
    
    //user input
    string termination_char;
    while (termination_char != "x") {
        
        cin.clear();
        
        string input_string;
        
        cout << "Enter a string(enter x at any time to terminate program): ";
        
        cin >> input_string;
        
        cout << endl;
        
        if (input_string == "x") {
            break;
        }
        
        //load the tape
        tm_tape.tape.push_back('B');
        for (int i = 0; i < input_string.length(); i++) {
            tm_tape.tape.push_back(input_string[i]);
        }
        tm_tape.tape.push_back('B');
        tm_tape.current_symbol = tm_tape.tape[1];
        
        //output initial state
        //cout << "[0]";
        tm_tape.output_contents();
        
        //now that there is an instruction, verify the state and symbol
        tm_tape.verify_state_and_symbol(tm_tape.current_state, tm_tape.current_symbol,tm_tape.move_in_direction);
        
        //clear the tape to get ready for another user input
        tm_tape.tape = {};
        
        tm_tape.current_state = '0'; //reset the state
        tm_tape.r_w_pos = 1;
        
    }
    
    return 0;
}

