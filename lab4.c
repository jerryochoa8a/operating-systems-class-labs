#include <stdio.h>
#include <stdlib.h>
// decalare global variables including linked list of blocks containing id,
//starting address, ending address, link to next node in list

typedef struct block{
    int id;
    int startAddy;
    int endAddy;
    struct block *next;
} block_type;

block_type *head = NULL;
int phys_mem_size = 0;
int remaining_mem =0;



//********************************************************************
void option1() {
    // declare/initialize local variables
    int size = 0;

    // prompt for size of physical memory
    printf("Enter size of physical memory: ");
    scanf("%d", &size);

    // initilize remaining memory to size of physical memory
    phys_mem_size = size;
    remaining_mem = size;

    // allocate memory for linked list of blocks
    // create "dummy" block with id -1, staring/ending address of 0 and link of NULL
    block_type *dummy = malloc(sizeof *dummy);
    dummy->id = -1;
    dummy->startAddy = 0;
    dummy->endAddy = 0;
    dummy->next = NULL;

    head = dummy;

    return;
}
/********************************************************************/
void print_Allocation_Table() {
    // declare/initialize local variables
    block_type *current = head->next;

    // print header of table containing fields: ID, Start, End
    printf("\nID\tStart\tEnd\n");
    printf("--------------------\n");

    // print each block in list with while-loop, loop until end of list,
    //advancing "current block" pointer
    while (current != NULL) {
        printf("%d\t%d\t%d\n", current->id, current->startAddy, current->endAddy);
        current = current->next;
    }

    return;
}
/********************************************************************/
void option2() {
    // declare/initialize local variables
    int block_id;
    int block_size;

    // prompt for block id & block size
    printf("Enter block ID: " );
    scanf("%d", &block_id);
    printf("Enter block size: " );
    scanf("%d", &block_size);

    // if block size is larger than remaining memory, print message, return
    if (block_size > remaining_mem) {
        printf("Not enough memory\n");
        return;
    }

    // initialize "current block" to compare hole
    block_type *current = head->next;

    // while not end of list, loop
    //if duplicate id, print message, return
    while (current != NULL) {
        if (current->id == block_id) {
            printf("Block ID already exists\n");
            return;
        }
        current = current->next;
    }

    // if block list is "empty", allocate new block, set fields for new block,
    //link to block list, reduce remaining memory, print allocation table, return
    if (head->next == NULL) {
        block_type *new_block = malloc(sizeof *new_block);
        if (new_block == NULL) {
            printf("Unable to allocate memory for block\n");
            return;
        }
        new_block->id = block_id;
        new_block->startAddy = 0;
        new_block->endAddy = block_size;
        new_block->next = NULL;
        head->next = new_block;
        remaining_mem -= block_size;
        print_Allocation_Table();
        return;
    }

    // initialize "current block" to compare hole
    current = head;

    // while not end of list, loop
    while (current->next != NULL) {
        //set values for start and end of current hole
        int hole_start = current->endAddy;
        int hole_end = current->next->startAddy;

        // if block fits in hole, allocate new block, set fields for new
        //block, link to block list, reduce remaining memory, print allocation table, return
        if (hole_end - hole_start >= block_size) {
            block_type *new_block = malloc(sizeof *new_block);
            if (new_block == NULL) {
                printf("Unable to allocate memory for block\n");
                return;
            }
            new_block->id = block_id;
            new_block->startAddy = hole_start;
            new_block->endAddy = hole_start + block_size;
            new_block->next = current->next;
            current->next = new_block;
            remaining_mem -= block_size;
            print_Allocation_Table();
            return;
        }

        // advance "current block" pointer
        current = current->next;
    }

    if (phys_mem_size - current->endAddy >= block_size) {
        block_type *new_block = malloc(sizeof *new_block);
        if (new_block == NULL) {
            printf("Unable to allocate memory for block\n");
            return;
        }
        new_block->id = block_id;
        new_block->startAddy = current->endAddy;
        new_block->endAddy = current->endAddy + block_size;
        new_block->next = NULL;
        current->next = new_block;
        remaining_mem -= block_size;
        print_Allocation_Table();
    } else {
        // if end of list reached, print message no fitting hole
        printf("No fitting hole found\n");
    }
    return;
}
/***************************************************************/
void option3() {
    // declare/initialize local variables
    int block_id;
    int block_size;
    int best_start = 0;
    int best_size = phys_mem_size + 1;
    int found_hole = 0;
    block_type *current;
    block_type *best_previous = NULL;

    // prompt for block id & block size
    printf("Enter block ID: ");
    scanf("%d", &block_id);
    printf("Enter block size: ");
    scanf("%d", &block_size);

    // if block size is larger than remaining memory, print message, return
    if (block_size > remaining_mem) {
        printf("Not enough memory\n");
        return;
    }

    // initialize "current block" to compare hole
    current = head->next;

    // while not end of list, loop
    //if duplicate id, print message, return
    while (current != NULL) {
        if (current->id == block_id) {
            printf("Block ID already exists\n");
            return;
        }
        current = current->next;
    }

    // if block list is "empty", allocate new block, set fields for new block,
    //link to block list, reduce remaining memory, print allocation table, return
    if (head->next == NULL) {
        block_type *new_block = malloc(sizeof *new_block);
        if (new_block == NULL) {
            printf("Unable to allocate memory for block\n");
            return;
        }
        new_block->id = block_id;
        new_block->startAddy = 0;
        new_block->endAddy = block_size;
        new_block->next = NULL;
        head->next = new_block;
        remaining_mem -= block_size;
        print_Allocation_Table();
        return;
    }

    // initialize "current block" to compare hole
    current = head;

    // while not end of list, loop
    while (current != NULL) {
        //set values for start and end of current hole
        int hole_start = current->endAddy;
        int hole_end = (current->next != NULL)
            ? current->next->startAddy
            : phys_mem_size;
        int hole_size = hole_end - hole_start;

        // if block fits in hole,
        if (hole_size >= block_size) {
            //set flag "at least one" fitting hole found
            found_hole = 1;

            // if current hole is smaller than best so far
            if (hole_size < best_size) {
                // set new value for "best so far", "best start", copy
                //"best block" to current block
                best_size = hole_size;
                best_start = hole_start;
                best_previous = current;
            }
        }

        //advance "current block" pointer
        current = current->next;
    }

    // if no hole was found large enough, print message, return
    if (!found_hole) {
        printf("No fitting hole found\n");
        return;
    }

    // allocated new block, set fields for new block, link to block list, reduce
    //remaining memory, print allocation table
    block_type *new_block = malloc(sizeof *new_block);
    if (new_block == NULL) {
        printf("Unable to allocate memory for block\n");
        return;
    }
    new_block->id = block_id;
    new_block->startAddy = best_start;
    new_block->endAddy = best_start + block_size;
    new_block->next = best_previous->next;
    best_previous->next = new_block;
    remaining_mem -= block_size;
    print_Allocation_Table();
    return;
}
/********************************************************************/
void option4() {
    // declare/initialize local variables
    int block_id;
    block_type *previous = head;
    block_type *current;

    // prompt for block id
    printf("Enter block ID: ");
    scanf("%d", &block_id);

    // initialize "current block"
    current = head->next;

    // while id not found and end of block list not reached
    while (current != NULL && current->id != block_id) {
        // advance "previous block" pointer and "current block" pointer
        previous = current;
        current = current->next;
    }

    // if "current block" is NULL, print message id not found
    if (current == NULL) {
        printf("Block ID not found\n");
        return;
    }

    // else remove block, adjusting "previous block" pointer around it, increment
    //remaining memory with block size, free block with matching id, print allocation
    //table
    previous->next = current->next;
    remaining_mem += current->endAddy - current->startAddy;
    free(current);
    print_Allocation_Table();
    return;
}
/********************************************************************/
void option5() {
    // declare/initialize local variables
    int next_address = 0;
    block_type *current;

    // initialize "current block"
    current = head->next;

    // while end of block list not reached
    while (current != NULL) {
        int block_size = current->endAddy - current->startAddy;

        // adjust start and end fields of each block, compacting together
        current->startAddy = next_address;
        current->endAddy = next_address + block_size;
        next_address = current->endAddy;
        current = current->next;
    }

    //print allocation table
    print_Allocation_Table();
    return;
}
/********************************************************************/
// THIS FUNCTION NEEDS TO BE RECURSIVE
void option6(block_type *node) {
    // if node is NULL return
    if (node == NULL) {
        return;
    }

    // else call self on link field of node, free node
    option6(node->next);
    free(node);
    return;
}
//*************************************************************
int main() {
    // declare local vars
    int userInput;
    int quit = 0;

    // while user has not chosen to quit
    while (quit==0)
    {
            
        // print menu of options
        printf("\nHole-Fitting Algorithm\n");
        printf("------------------\n");
        printf("1) Enter parameters\n");
        printf("2) Allocate memory for block using First-fit\n");
        printf("3) Allocate memory for block using Best-fit\n");
        printf("4) Deallocate memory for block\n");
        printf("5) Defragment memory\n");
        printf("6) Quit Program\n");
        
        // prompt for menu selection
        printf("Enter Selection: ");
        scanf("%d", &userInput);
        
        // call appropriate procedure based on choice--use switch statement or
        //series of if, else if, else statements
        switch (userInput) {
            case 1:
                option1();
                break;
            
            case 2:
                option2();
                break;
            
            case 3:
                option3();
                break;
            
            case 4:
                option4();
                break;

            case 5:
                option5();
                break;
            
            case 6:
                option6(head);
                printf("Quitting program....\n");
                quit = 1;
                break;
            
            default:
                printf("please pick an option from the list");
                break;
        }
    
    } // while loop
    return 1; // indicates success
} // end of procedure
