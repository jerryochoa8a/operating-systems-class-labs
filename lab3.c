#include <stdio.h>
#include <stdlib.h>
// Declare dynamic arrays/vectors and global variables
int numResources = 0;
int numProcesses = 0;
int *resource = NULL;
int *available = NULL;
int *maxclaim = NULL;
int *allocated = NULL;
int *need = NULL;
//*********************************************************

void print_Vector(int *vector, char *title) {
// declare local variables
int j;
// for loop j: print each resource index
printf("%s\n", title);
for (j = 0; j < numResources; j++) {
    printf("  r%d ", j);
}
printf("\n");
// for loop j: print value of vector[j]
for (j = 0; j < numResources; j++) {
    printf("  %d ", vector[j]);
}
printf("\n");
return;
}
//*************************************************************
void print_Matrix(int *matrix, char *title) {
// declare local variables
int i;
int j;
printf("%s\n", title);
// for loop j: print each resource index
for (j = 0; j < numResources; j++) {
    printf("  r%d ", j);
}
printf("\n");
// for each process i:
for (i = 0; i < numProcesses; i++) {
// for each resource j:
    printf("p%d ", i);
    for (j = 0; j < numResources; j++) {
// print value of matrix[i,j]
        printf("%d   ", matrix[i * numResources + j]);
    }
    printf("\n");
}
return;
}
//**************************************************************
void option1() {
// declare local variables
int i;
int j;

// prompt for number of resources
printf("Enter number of resources: ");
scanf("%d", &numResources);

// allocate memory for vectors
resource = malloc(numResources * sizeof(int));
available = malloc(numResources * sizeof(int));

// for each resource, prompt for number of units, set resource and available
// vectors indices
printf("Enter number of units for resources (r0 to r%d): ", numResources - 1);
for (j = 0; j < numResources; j++) {
    scanf("%d", &resource[j]);
    available[j] = resource[j];
}

// prompt for number of processes
printf("Enter number of processes: ");
scanf("%d", &numProcesses);

// allocate memory for arrays
maxclaim = malloc(numProcesses * numResources * sizeof(int));
allocated = malloc(numProcesses * numResources * sizeof(int));
need = malloc(numProcesses * numResources * sizeof(int));

// for each process, for each resource, prompt for maximum number of units
// requested by process, update maxclaim and need arrays
for (i = 0; i < numProcesses; i++) {
    printf("Enter maximum number of units process p%d will claim from each resource (r0 to r%d): ", i, numResources - 1);
    for (j = 0; j < numResources; j++) {
        scanf("%d", &maxclaim[i * numResources + j]);
        need[i * numResources + j] = maxclaim[i * numResources + j];
    }
}

// for each process, for each resource, prompt for number of resource units
// allocated to process
for (i = 0; i < numProcesses; i++) {
    printf("Enter number of units of each resource (r0 to r%d) currently allocated to process p%d: ", numResources - 1, i);
    for (j = 0; j < numResources; j++) {
        scanf("%d", &allocated[i * numResources + j]);
        need[i * numResources + j] -= allocated[i * numResources + j];
        available[j] -= allocated[i * numResources + j];
    }
}

// print resource vector, available vector, maxclaim array, allocated array,
// need array
print_Vector(resource, "Resources:");
printf("\n");
print_Vector(available, "Available:");
printf("\n");
print_Matrix(maxclaim, "Max Claim:");
printf("\n");
print_Matrix(allocated, "Allocated:");
printf("\n");
print_Matrix(need, "Need:");
return;
}
//**************************************************************
void option2() {
// declare local variables
int process;
int resourceIndex;
int units;
// prompt for process, resource, and number of units requested
printf("Enter requesting process: p");
scanf("%d", &process);

printf("Enter requested resource: r");
scanf("%d", &resourceIndex);

printf("Enter number of units process p%d is requesting from resource r%d: ", process, resourceIndex);
scanf("%d", &units);
// if enough units available and request is less than need
if (process >= 0 && process < numProcesses && resourceIndex >= 0 &&
    resourceIndex < numResources && units > 0 &&
    units <= available[resourceIndex] &&
    units <= need[process * numResources + resourceIndex]) {
// reduce number of available units
    available[resourceIndex] -= units;
// increase number of allocated units
    allocated[process * numResources + resourceIndex] += units;
// reduce number of needed units
    need[process * numResources + resourceIndex] -= units;
// print updated available, allocated, and need vectors/matrices
    print_Vector(available, "Available:");
    print_Matrix(allocated, "Allocated:");
    print_Matrix(need, "Need:");
// else
} else {
// print message that request was denied
    printf("Request denied\n");
}
return;
}
//**************************************************************
void option3() {
// declare local variables
int process;
int resourceIndex;
int units;
// prompt for process, resource, and number of units requested
printf("Enter releasing process: p");
scanf("%d", &process);
printf("Enter released resource: r");
scanf("%d", &resourceIndex);
printf("Enter number of units process p%d is releasing from resource r%d: ", process, resourceIndex);
scanf("%d", &units);
// if enough units allocated
if (process >= 0 && process < numProcesses && resourceIndex >= 0 &&
    resourceIndex < numResources && units > 0 &&
    units <= allocated[process * numResources + resourceIndex]) {
// increase number of available units
    available[resourceIndex] += units;
// reduce number of allocated units
    allocated[process * numResources + resourceIndex] -= units;
// increase number of needed units
    need[process * numResources + resourceIndex] += units;
// print updated available, allocated, and need vectors/matrices
    print_Vector(available, "Available:");
    print_Matrix(allocated, "Allocated:");
    print_Matrix(need, "Need:");
// else
} else {
// print message that release cannot be performed
    printf("Release cannot be performed\n");
}
return;
}
//******************************************************************
void option4() {
// declare local variables
int i;
int j;
int sequencedProcesses;
int processCompleted;
int safe;
int *processed;
int *sequence;
int *work;
// while not all processes are processed
sequencedProcesses = 0;
processed = calloc(numProcesses, sizeof(int));
sequence = malloc(numProcesses * sizeof(int));
work = malloc(numResources * sizeof(int));
for (j = 0; j < numResources; j++) {
    work[j] = available[j];
}
while (sequencedProcesses < numProcesses) {
// for each process
    processCompleted = 0;
    for (i = 0; i < numProcesses; i++) {
// if process has not been processed yet
        if (!processed[i]) {
// print message comparing need vector with available
// vector
            printf("Comparing: < ");
            for (j = 0; j < numResources; j++) {
                printf("%d ", need[i * numResources + j]);
            }
            printf("> <= < ");
            for (j = 0; j < numResources; j++) {
                printf("%d ", work[j]);
            }
            printf("> : ");
// for each resource
// check for safe processing by comparing process'
// need vector to available vector
            safe = 1;
            for (j = 0; j < numResources; j++) {
                if (need[i * numResources + j] > work[j]) {
                    safe = 0;
                }
            }
// if each resource is available
            if (safe) {
// print message that process can be processed
                printf("Process p%d can be sequenced\n", i);
// update number of available units of resource
                for (j = 0; j < numResources; j++) {
                    work[j] += allocated[i * numResources + j];
                }
// for each resource
// free all resources allocated to process
// increment number of sequenced processes
                processed[i] = 1;
                sequence[sequencedProcesses++] = i;
                processCompleted = 1;
            } else {
// else print message that process cannot be processed
                printf("Process p%d cannot be sequenced\n", i);
            }
        }
    }
//if (no process was processed in the final round of the for-loop)
    if (!processCompleted && sequencedProcesses < numProcesses) {
// print message of deadlock among processes not processed
        printf("Deadlock among processes not processed\n");
        break;
    }
}
// else print safe sequence of processes
if (sequencedProcesses == numProcesses) {
    printf("Safe sequence of processes:");
    for (i = 0; i < sequencedProcesses; i++) {
        printf(" p%d", sequence[i]);
    }
    printf("\n");
}
free(processed);
free(sequence);
free(work);
return;
}
//******************************************************************
void option5() {
// check if vectors/array are not NULL--if so, free each vector/array );
printf("Quitting program...\n");
if (resource != NULL) {
    free(resource);
    resource = NULL;
}
if (available != NULL) {
    free(available);
    available = NULL;
}
if (maxclaim != NULL) {
    free(maxclaim);
    maxclaim = NULL;
}
if (allocated != NULL) {
    free(allocated);
    allocated = NULL;
}
if (need != NULL) {
    free(need);
    need = NULL;
}
return;
}
//*************************************************************
int main() {
// declare local vars
int userInput;
int loop = 0;
// while user has not chosen to quit
while (loop==0)
{
    // print menu of options
    printf("\nBanker's Algorithm\n");
    printf("------------------\n");
    printf("1) Enter claim graph\n");
    printf("2) Request resource\n");
    printf("3) Release resource\n");
    printf("4) Determine safe sequence\n");
    printf("5) Quit program\n");
    
    // prompt for menu selection
    printf("Enter Selection: ");
    scanf("%d", &userInput);

    // call appropriate procedure based on choice--use switch statement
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
            loop = 1;
            break;
        
        default:
            printf("please pick an option from the list");
            break;
    }
    
    
}// while loop


return 1; // indicates success

} // end of procedure
