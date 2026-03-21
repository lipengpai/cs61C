/* Include the system headers we need */
#include <stdlib.h>
#include <stdio.h>

/* Include our header */
#include "ex7_vector.h"

/* Define what our struct is */
struct vector_t {
    size_t size;
    int *data;
};

/* Utility function to handle allocation failures. In this
   case we print a message and exit. */
static void allocation_failed() {
    fprintf(stderr, "Out of memory.\n");
    exit(1);
}

/* Bad example of how to create a new vector */
vector_t *bad_vector_new() {
    /* Create the vector and a pointer to it */
    vector_t *retval, v;
    retval = &v;

    /* Initialize attributes */
    retval->size = 1;
    retval->data = malloc(sizeof(int));
    if (retval->data == NULL) {
        allocation_failed();
    }

    retval->data[0] = 0;
    return retval;
}

/* Create a new vector with a size (length) of 1 and set its single component to zero... the
   right way */
/* TODO: uncomment the code that is preceded by // */
vector_t *vector_new() {
    /* Declare what this function will return */
    vector_t *retval;

    /* First, we need to allocate memory on the heap for the struct */
    retval = (vector_t*) malloc(1*sizeof(vector_t));

    /* Check our return value to make sure we got memory */
    if (retval == NULL) {
        allocation_failed();
    }

    /* Now we need to initialize our data.
       Since retval->data should be able to dynamically grow,
       what do you need to do? */
    retval->size = 1/* YOUR CODE HERE */;
    retval->data = (int*) malloc(sizeof(int))/* YOUR CODE HERE */;

    /* Check the data attribute of our vector to make sure we got memory */
    if (retval ->data == NULL) {
         free(retval);				//Why is this line necessary?
         allocation_failed();
    }

    /* Complete the initialization by setting the single component to zero */
    retval->data[0] = 0;

    /* and return... */
    return retval; /* UPDATE RETURN VALUE */
}

/* Return the value at the specified location/component "loc" of the vector */
int vector_get(vector_t *v, size_t loc) {

    /* If we are passed a NULL pointer for our vector, complain about it and exit. */
    if(v == NULL) {
        fprintf(stderr, "vector_get: passed a NULL vector.\n");
        abort();
    }

    /* If the requested location is higher than we have allocated, return 0.
     * Otherwise, return what is in the passed location.
     */
    /* YOUR CODE HERE */
    if(v->size <= loc){
        return 0;
    }
    return v->data[loc];
}

/* Free up the memory allocated for the passed vector.
   Remember, you need to free up ALL the memory that was allocated. */
void vector_delete(vector_t *v) {
    /* YOUR CODE HERE */
    //不是链表,只需要free头指针即可
    /*
        int cnt = 0;
    int total = v->size;
    while(cnt < total){
        int* temp = v->data;
        v->data = v->data + 1;
        free(temp);
        cnt++;
    }
    free(v);
    */
    if (v) {
        free(v->data);
        free(v);
    }
}

/* Set a value in the vector, allocating additional memory if necessary. 
   If the extra memory allocation fails, call allocation_failed(). */
void vector_set(vector_t *v, size_t loc, int value) {
    /* What do you need to do if the location is greater than the size we have
     * allocated?  Remember that unset locations should contain a value of 0.
     */

    /* YOUR CODE HERE */
    if(v->size > loc){
        v->data[loc] = value;
    }
    /*
        else{
        vector_t* new_vec = (vector_t*) malloc( (loc + 1) * sizeof(vector_t));//你创建了一组vector??
        new_vec->size = v->size + 1;
        new_vec->data = (int*) malloc( (loc + 1) * sizeof(int));
        int i;
        for(i = 0;i<v->size;i++){
            new_vec->data[i] = v->data[i];
        }
        for(i = v->size;i<loc+1;i++){
            new_vec->data[i] = 0;
        }
        new_vec->data[loc] = value; 
        vector_delete(v);
        v = new_vec ;
    }
    */
    else{
        if (loc >= v->size) {
            vector_t *new_vec = malloc(sizeof(vector_t));
            new_vec->size = loc + 1;
            new_vec->data = calloc(new_vec->size, sizeof(int));  // 0-init
            // 拷贝原数据
            for (size_t i=0; i<v->size; ++i) {
                new_vec->data[i] = v->data[i];
            }
            // 不要free(v)，只释放v->data，然后替换新data
            free(v->data);
            v->data = new_vec->data;
            v->size = new_vec->size;
            free(new_vec);  // 这里只需要free结构体本身，data已交由v管理
        }
        v->data[loc] = value;
        }
}
