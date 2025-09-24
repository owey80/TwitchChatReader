#include <stdlib.h>
#include <stdio.h>
#include <string.h> 
#include <zmq.h>

void choice_1_data(){
    printf("Reading twitch chat until you input 0: \n");
    while(1){
        int inputted_value;
        scanf("%d", &inputted_value);
        if(inputted_value == 0){
            void* context = zmq_ctx_new();
            void* socket = zmq_socket(context, ZMQ_PUSH);
            zmq_connect(socket, "tcp://localhost:5555");
    
            const char* message = "0";
            zmq_send(socket, message, strlen(message), 0);
    
            zmq_close(socket);
            zmq_ctx_destroy(context);
                return;
            } 
    }
}


void choice_1_start(){
    printf("Please enter the name of a twitch channel whose chat you would like to track: \n");
    char* inputted_string;
    scanf("%s", &inputted_string);

    FILE* file = fopen("streamername.txt", "w");
    fprintf(file, "%s\n", inputted_string);
    fclose(file);

    printf("Please enter 1 if you would like to track a word / phrase or 2 if you would like to track a specific twitch users messages or 0 to see the chats how they are: ");
    int userschoice;
    scanf("%d", &userschoice);

    if(userschoice == 1){
        char* tracked_word;
        printf("Please enter the word or phrase you would like to track: ");
        scanf("%s", &tracked_word);

        FILE* file = fopen("wordtrack.txt", "w");
        fprintf(file, "%s\n", tracked_word);
        fclose(file);


        void* context = zmq_ctx_new();
        void* socket = zmq_socket(context, ZMQ_PUSH);
        zmq_connect(socket, "tcp://localhost:5555");

        const char* message = "2";
        zmq_send(socket, message, strlen(message), 0);

        zmq_close(socket);
        zmq_ctx_destroy(context);
    }

    if(userschoice == 2){
        char* tracked_user;
        printf("Please enter the name of the user you would like to track: ");
        scanf("%s", &tracked_user);

        FILE* file = fopen("usertrack.txt", "w");
        fprintf(file, "%s\n", tracked_user);
        fclose(file);

        void* context = zmq_ctx_new();
        void* socket = zmq_socket(context, ZMQ_PUSH);
        zmq_connect(socket, "tcp://localhost:5555");

        const char* message = "3";
        zmq_send(socket, message, strlen(message), 0);

        zmq_close(socket);
        zmq_ctx_destroy(context);
    }

    if(userschoice == 0){
        void* context = zmq_ctx_new();
        void* socket = zmq_socket(context, ZMQ_PUSH);
        zmq_connect(socket, "tcp://localhost:5555");

        const char* message = "1";
        zmq_send(socket, message, strlen(message), 0);

        zmq_close(socket);
        zmq_ctx_destroy(context);
    }

    choice_1_data();
    return;
}

void choice_2(){
    printf("Welcome to Twitch Chat Reading.\n");
    printf("Through this program, you will first input the name of the Twitch streamer whose chat you would like to track. This will read all of the chat messages until you stop it.\n");
    printf("If you choose to track a specific word, then only messages that contain that word will be tracked.\n");
    printf("If you choose to track a twitch username you will be prompted to pick a username. Once you input a username, then all of the messages from the inputted user will be tracked.\n");
    printf("If you choose neither of these options, then you can just see the twitch chats how they are with no specifities in the tracking \n\n\n");
    return;
}

void main_program(){
    printf("Welcome to Twitch Chat Reading:\n");
    printf("Please enter the number that correlates with the option you want. :)\n\n");
    printf("1. Begin the program\n");
    printf("2. Read the instructions for the program.\n");
    printf("3. Exit the program.\n");
    int userchoice;
    scanf("%d", &userchoice);

    printf("\n\n\n\n");

    if(userchoice == 1){
        choice_1_start();
        main_program();
        return;
    }

    else if(userchoice == 2){
        choice_2();
        main_program();
        return;
    }

    else if(userchoice == 3){
        printf("Thanks for using the program. Goodbye! :)\n");
        return;
    }

    else{
        printf("Invalid input, try again\n");
        main_program();
        return;
    }
}

int main(){
    main_program();
    return 0;
}