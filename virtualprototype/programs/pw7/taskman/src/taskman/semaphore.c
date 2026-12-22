#include <defs.h>
#include <taskman/semaphore.h>
#include <stdio.h>

#include <implement_me.h>

__global static struct taskman_handler semaphore_handler;

enum Operation {DOWN, UP};
struct wait_data {
    // to be passed as an argument.
    // what kind of data do we need to put here
    // so that the semaphore works correctly?
    struct taskman_semaphore* semaphore;
    enum Operation operation;
};

static int impl(struct wait_data* wait_data) {
    // implement the semaphore logic here
    // do not forget to check the header file
    // IMPLEMENT_ME;
    switch(wait_data->operation) {
        case DOWN:
            if (wait_data->semaphore->count == 0) return 0;
            --wait_data->semaphore->count;
            return 1;
        case UP: 
            if (wait_data->semaphore->count >= wait_data->semaphore->max) 
                return 0;
            ++wait_data->semaphore->count;
            return 1;
        default:
            printf(
                "Invalid semaphore operation: %d\n"
                "Expected DOWN (0) or UP (1)\n",
                (int)wait_data->operation
            );

            die_if_not(0);
            return 0;
    }
}

static int on_wait(struct taskman_handler* handler, void* stack, void* arg) {
    UNUSED(handler);
    UNUSED(stack);

    return impl((struct wait_data*)arg);
}

static int can_resume(struct taskman_handler* handler, void* stack, void* arg) {
    UNUSED(handler);
    UNUSED(stack);

    return impl((struct wait_data*)arg);
}

static void loop(struct taskman_handler* handler) {
    UNUSED(handler);
}

/* END SOLUTION */

void taskman_semaphore_glinit() {
    semaphore_handler.name = "semaphore";
    semaphore_handler.on_wait = &on_wait;
    semaphore_handler.can_resume = &can_resume;
    semaphore_handler.loop = &loop;

    taskman_register(&semaphore_handler);
}

void taskman_semaphore_init(
    struct taskman_semaphore* semaphore,
    uint32_t initial,
    uint32_t max
) {
    semaphore->count = initial;
    semaphore->max = max;
}

void __no_optimize taskman_semaphore_down(struct taskman_semaphore* semaphore) {
    // IMPLEMENT_ME;
    struct wait_data wait_dat = {semaphore, DOWN};
    taskman_wait(&semaphore_handler, &wait_dat);
}

void __no_optimize taskman_semaphore_up(struct taskman_semaphore* semaphore) {
    // IMPLEMENT_ME;
    struct wait_data wait_dat = {semaphore, UP};
    taskman_wait(&semaphore_handler, &wait_dat);
}
