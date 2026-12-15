#include <stdio.h>
#include <string.h>
#include <math.h>

// I want user to be able to put in the subject.
// Then after user can put in assignment types
// Then user can type in weights of each assignment
// Then finally user can type in grades and it will do the math


// ---------------------------------------------------------------------------------

static const char *GRADES[] = {"A+", "A", "A-", "B+", "B", "B-", "C+", "C", "C-",
     "D", "E"};
static const double LOWESTREQ[] = {90,  85,   80,   75,  70,   65,   60,
      55,   50,  40,   0};

#define NUMBANDS (sizeof GRADES / sizeof GRADES[0])

#define MAX_LINE 225
#define MAX_ITEMS 50

// ---------------------------------------------------------------------------------

// structure for the assesment 
struct assesment {
    char assesmentType[MAX_LINE + 1];
    double weight; // weight of how assesment
    double mark; // mark gotten on the assesment
};

static void clearLine(void){
    int c;
    while ((c = getchar()) != '\n' && c != EOF){
        //nothing to do
    }
}

double addUp(struct assesment *items, int count, double *totalWeight);
void Calc(double earned, double finalWeight);
int readAssesment(struct assesment *items);
// the main fuction
int main(void)
{
    char s[50];
    printf("What is the name of the subject? ");
    if (scanf(" %49[^\n]", s) != 1) return 1;
    clearLine();

    struct assesment items[MAX_ITEMS];
    int count = readAssesment(items);
    if (count == 0)
        return 1;
    
    double totalWeight;
    double earned = addUp(items, count, &totalWeight);
    double finalWeight = 100 -  totalWeight;


    if (finalWeight <= 0)
    {
        printf("No final left: your weights already add up to 100%%.\n");
        return 0;
    }

    printf("\n%s: What you need in the final\n", s);

    Calc(earned, finalWeight);
    return 0;


}

//finds the grade of the assesment given
static const char *userGrade(double mark)
{
    for(size_t i = 0; i < NUMBANDS; i++)
        if(mark >= LOWESTREQ[i])
            return GRADES[i];
    
    return "E";
        
}

static int readNumber(double min, double max, double *out)

{
    while (1) {
        int got = scanf("%lf", out);     //got = how many things scaf read

        if (got == EOF) // if got is "end of input"
            return 0;
        
        clearLine();   //bin the rest of the line 

        if (got == 1 && *out >= min && *out <= max) 
            return 1;
        
        printf("Must be a number form %g to %g. Try again: ", min, max);

    }
}

//Next stpe add so that user can enter each assesment type with their grades
int readAssesment(struct assesment *items)
{
    double n; //saves the number of assesments the user has

    //asking how many assestment types in total there is
    printf("In total how many tests, assingments, tutorials, labs, and quizzes are there? (Excluding final exam)");
    
    while (1) {
        if (!readNumber(1, MAX_ITEMS, &n)) // &n gives the address so readNumber can read
            return 0;
        if (n == (int)n)
            break;  // break -- leave the loop now
        printf("Must be a whole number. Try again: ");
    }
    int count = (int)n; 

    //asking for the first assesment
    for (int i = 0; i < count; i++) 
    {
        printf("Assesment %d name (e.g Lab 1, Midterm Test): ", i + 1);
        if (scanf(" %225[^\n]", items[i].assesmentType) != 1)
            return 0;
        clearLine(); //bin anything over 225 char
        
        printf("Weight of %s (%%): ", items[i].assesmentType);
        if (!readNumber(0, 100, &items[i].weight)) {
            return 0;
        }

        //get the users mark and store it
        printf("Mark you got in %s (%%): ", items[i].assesmentType);
        if (!readNumber(0, 100, &items[i].mark)) {
            
            return 0;

        }

    }
     return count; //everything worked: send back how many were entered
}

//next add the math behind calculating the final mark

double addUp(struct assesment *items, int count, double *totalWeight)
{
    // find how much is of overall grade is already earned
    // the remaining fromm 100 - earned gives weight of final 
    // (cutoff mark - earned * 100) / weight of final 
    //using that gives us the equation where we can loop through each cutoff to find required mark
    double earned = 0;
    *totalWeight = 0;

    for (int i = 0; i < count; i ++) 
    {
        earned  +=(items[i].weight * items[i].mark) / 100;
        *totalWeight += items[i].weight;
    }
    return earned;
}

void Calc(double earned, double finalWeight)
{
    for (int i = 0; i < NUMBANDS; i++)
    {
        double needed = (LOWESTREQ[i] - earned) * 100 / finalWeight;

        if (needed > 100)
        {
            printf("%-2s: not possible :(\n", GRADES[i]);
        }
        else if (needed <= 0)
            printf("%-2s: Already got :)\n", GRADES[i]);
        
        else
            printf("%-2s: need %.1f%% in the final\n", GRADES[i], needed);

    }
}