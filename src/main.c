#include "main.h"

#define CNT_TIMER_MAX                   50 // Max count for timer ticks

int timed_100ms(void* p)
{
    global_var* var = (global_var*)p;
    printf("Timer tick: 100ms, %d\n", var->cnt++);



    if(var->cnt >= CNT_TIMER_MAX) {
        printf("Timer 100ms reached %d ticks, stopping timer.\n", CNT_TIMER_MAX);
        return 1; // Stop the timer
    }
    return 0; // Continue the timer
}

// int timed_1000ms(void* p)
int timed_1000ms(global_var* var)
{
    // global_var* var = (global_var*)p;
    printf("Timer tick: 1s, %d\n", var->cnt);
    
    

    if(var->cnt >= CNT_TIMER_MAX) {
        printf("Timer 1s reached %d ticks, stopping timer.\n", CNT_TIMER_MAX);
        return 1; // Stop the timer
    }
    return 0; // Continue the timer
}

int main(int argc, char** argv) 
{
    printf("Hello, World!\n");

    if (argc > 1) {
        printf("Arguments passed:\n");
        for (int i = 0; i < argc; i++) {
            printf("argv[%d]: \"%s\"\n", i, argv[i]);
            switch (i) {
            case 1:
                printf("file name: \"%s\"\n", argv[i]);
                // file = argv[i];
                break;
            case 2:
                printf("This is the second argument.\n");
                break;
            default:
                printf("This is argument number %d.\n", i);
                break;
            }
        }
    } else {
        printf("No arguments passed.\n");
    }

    // global_var var = {0};

    // var.timer1 = soft_timer_create(100, timed_100ms, &var);
    // var.timer2 = soft_timer_create(1000, (int(*)(void*))timed_1000ms, &var);

    // while(var.timer1->running || var.timer2->running) {
    //     usleep(100 * 1000); // Sleep 100ms
    // }
    
    // soft_timer_destroy(var.timer1);
    // soft_timer_destroy(var.timer2);

    unsigned char key[16] = {0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff}; // 16 bytes for AES-128
    char plaintext  [16] = "Hello, AES!"; // 16 bytes plaintext
    char ciphertext [16];

    aes_error_t err = aes_encrypt((uint8_t*)plaintext, (uint8_t*)ciphertext, (uint8_t*)key, AES_KEY_SIZE_128);
    if (err == AES_SUCCESS) {
        printf("Encryption successful!\n");
        printf("Ciphertext: ");
        for (int i = 0; i < 16; i++) {
            printf("%02x ", (unsigned char)ciphertext[i]);
        }
        printf("\n");
    } else {
        printf("Encryption failed: %s\n", aes_error_to_string(err));
    }

    char b[4];
    memcpy(b, ciphertext, 4);
    memcpy(plaintext, ciphertext, 4);
    
    long long i = 0;
    for(; i < 5000000; i++){
        if(i % 100000 == 0){
            printf("i = %lld\n", i);
        }
        aes_error_t err = aes_encrypt((uint8_t*)plaintext, (uint8_t*)ciphertext, (uint8_t*)key, AES_KEY_SIZE_128);
        if(err == AES_SUCCESS){
            if(!memcmp(b, ciphertext, 4)){
                break;
            }
            memcpy(plaintext, ciphertext, 4);
        }
    }

    printf("i = %lld\n", i);

    return 0;
}
