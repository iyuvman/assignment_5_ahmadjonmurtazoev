// inheritance.c
// CS50 Pset: Inheritance (complete implementation)

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Each person has two parents and two alleles
typedef struct person
{
    struct person *parents[2];
    char alleles[2];
} person;

// Function prototypes
person *create_family(int generations);
void print_family(person *p, int generation);
void free_family(person *p);
char random_allele(void);

int main(void)
{
    // Seed random number generator
    srandom(time(0));

    // Number of generations to create (you can change this for testing)
    const int GENERATIONS = 3;

    // Create a new family with GENERATIONS generations
    person *p = create_family(GENERATIONS);

    // Print family tree of blood types
    print_family(p, 0);

    // Free memory
    free_family(p);

    return 0;
}

// Create a family with `generations` generations.
// Returns a pointer to the youngest person (generation 0).
person *create_family(int generations)
{
    // Allocate memory for new person
    person *new_person = malloc(sizeof(person));
    if (new_person == NULL)
    {
        fprintf(stderr, "Memory allocation failed.\n");
        return NULL;
    }

    // Base case: oldest generation
    if (generations <= 1)
    {
        new_person->parents[0] = NULL;
        new_person->parents[1] = NULL;
        new_person->alleles[0] = random_allele();
        new_person->alleles[1] = random_allele();
    }
    else
    {
        // Recursively create parents
        new_person->parents[0] = create_family(generations - 1);
        new_person->parents[1] = create_family(generations - 1);

        // If creating parents failed (NULL), free and return NULL
        if (new_person->parents[0] == NULL || new_person->parents[1] == NULL)
        {
            free(new_person->parents[0]);
            free(new_person->parents[1]);
            free(new_person);
            return NULL;
        }

        // Inherit one random allele from each parent
        new_person->alleles[0] = new_person->parents[0]->alleles[random() % 2];
        new_person->alleles[1] = new_person->parents[1]->alleles[random() % 2];
    }

    return new_person;
}

// Print family tree recursively.
// generation = 0 is the child, higher numbers are older generations.
void print_family(person *p, int generation)
{
    if (p == NULL)
    {
        return;
    }

    // Indentation for readability
    for (int i = 0; i < generation * 4; i++)
    {
        printf(" ");
    }

    if (generation == 0)
    {
        printf("Child (Generation %d): blood type %c%c\n",
               generation, p->alleles[0], p->alleles[1]);
    }
    else if (generation == 1)
    {
        printf("    Parent (Generation %d): blood type %c%c\n",
               generation, p->alleles[0], p->alleles[1]);
    }
    else
    {
        printf("        Grandparent (Generation %d): blood type %c%c\n",
               generation, p->alleles[0], p->alleles[1]);
    }

    print_family(p->parents[0], generation + 1);
    print_family(p->parents[1], generation + 1);
}

// Free `p` and all ancestors of `p`.
void free_family(person *p)
{
    // Base case
    if (p == NULL)
    {
        return;
    }

    // Free parents recursively
    free_family(p->parents[0]);
    free_family(p->parents[1]);

    // Free current person
    free(p);
}

// Return a random blood type allele.
char random_allele(void)
{
    int r = random() % 3;
    if (r == 0)
    {
        return 'A';
    }
    else if (r == 1)
    {
        return 'B';
    }
    else
    {
        return 'O';
    }
}
