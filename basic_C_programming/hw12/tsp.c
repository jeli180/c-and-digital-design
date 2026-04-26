#include "tsp.h"

#include <stdio.h>
#include <math.h>
#include <stdlib.h>

/*

this function is implemented for you
int count_cities(char *filename)

1. opens the file at filename for reading
2. reads the amount of newlines in the file - this represents the number of cities
3. closes the file pointer and returns the number of cities

*/
int count_cities(char *filename)
{
    FILE *f = NULL;

    f = fopen(filename, "r");
    if (!f)
        return 0;

    int lines = 0;
    char buffer[256];

    while(fgets(buffer, sizeof(buffer), f) != NULL)
    {
        lines++;
    }

    fclose(f);
    return lines;
}

/*

struct city *get_city_by_id(struct city *city_ll, int target_id)

1. loop through the linked list until it gets to an element which has it's id == target_id
2. return the pointer to this element

*/
struct city *get_city_by_id(struct city *city_ll, int target_id)
{
    struct city * temp = city_ll;
    while (temp -> id != target_id && temp != NULL) {
        temp = temp -> next;
    }
    return temp; // replace this
}

/*

float distance_between_cities(struct city *city_ll, int city1_id, int city2_id)

1. find the city structs from the linked list for city1 and city2
1. return the distance from city1 to city2 by taking sqrt((x1 - x2) ^ 2 + (y1 - y2) ^ 2)

*/
float distance_between_cities(struct city *city_ll, int city1_id, int city2_id)
{
    struct city * first = get_city_by_id(city_ll, city1_id);
    struct city * second = get_city_by_id(city_ll, city2_id);
    float dx = (float)first -> x - (float)second -> x;
    float dy = (float)first -> y - (float)second -> y;
    return sqrtf(dx * dx + dy * dy);
}

/*

void free_city_list(struct city *city_ll)

1. free all elements of the linked list

*/
void free_city_list(struct city *city_ll)
{
    struct city * temp1 = city_ll;
    struct city * temp2;
    while (temp1 != NULL) {
        temp2 = temp1 -> next;
        free(temp1);
        temp1 = temp2;
    }
}

/*

struct city *read_cities(char *filename, int num_cities)

1. open filename for reading
2. read in each city from the file
    a. the format is "id x y"
3. store each read city in a linked list of (struct city)s - read tsp.h for information on struct city.
4. return the linked list of cities read from the file

*/
struct city *read_cities(char *filename, int num_cities)
{
    // open filename for reading and check if it was successful. if not, return NULL.
    FILE * fp = fopen(filename, "r");
    if (!fp) {
        return NULL;
    }
    // loop through the number of cities, reading in each three-integer city and storing it in a new element of the linked list
    // you will have to malloc memory for each city, and make sure that the function handles creating the first element correctly
    // make sure to initialize visited and next to 0 for each city
    int id, x, y;
    struct city * temp = malloc(sizeof(struct city));
    struct city * head = temp;
    for (int i = 0; i < num_cities; i++) {
        fscanf(fp, "%d %d %d", &id, &x, &y);
        temp -> id = id;
        temp -> x = x;
        temp -> y = y;
        temp -> visited = 0;
        if (i == num_cities - 1) {
            temp -> next = NULL;
        } else {
            struct city * new = malloc(sizeof(struct city));
            temp -> next = new;
            temp = new;
        }
    }
    fclose(fp);
    // close the file pointer and return the start of the city linked list

    return head; // replace this
}

/*

int find_closest_unvisited_city(struct city *city_ll, int target_id)

1. loop through all the cities in city_array
2. check each city's distance to the target_id city
3. if this city is closer than the previously found closest city, and is not the target_id city, update closest_id and closest_dist accordingly
4. return the closest city's id

*/
int find_closest_unvisited_city(struct city *city_ll, int target_id)
{
    // initialize variables
    int closest_id = -1;
    float closest_dist = INFINITY;
    float temp_dist;
    struct city * temp = city_ll;
    while (temp != NULL) {
        if (temp -> id != target_id && !temp -> visited) {
            temp_dist = distance_between_cities(city_ll, target_id, temp -> id);
            if (temp_dist < closest_dist) {
                closest_dist = temp_dist;
                closest_id = temp -> id;
            }
        }
        temp = temp -> next;
    }

    // loop through the entire linked list, searching for the closest city
    // use the helper function distance_between_cities you previously implemented

    // return the id of the closest city
    return closest_id; // replace this
}


/*

void print_city_path(struct city *city_ll, int num_cities, int start_city_id)

1. use the helper function to get the struct for the first city. mark it as visited
2. if start_city_id is outside the valid range (0 - num_cities), return 0.0
2. loop through the number of cities, finding the closest city to the current one and "visiting it"
3. when visiting a city, mark it as visited, add the distance to the city to total_distance
4. print "id -> id\n", oldID -> newID\
5. when all cities have been visited, return the total distance

*/
float print_city_path(struct city *city_ll, int num_cities, int start_city_id)
{
    // initialize variables
    double total_distance = 0.0;

    // if start_city_id is outside the valid range (0 - num_cities), return 0.0
    if (start_city_id > num_cities || start_city_id < 0) {return 0.0;}
    // find the city struct for the start_city_id and mark it as visited

    // use the helper get_city_by_id that you previously implemented
    struct city * start = get_city_by_id(city_ll, start_city_id);
    struct city * end;
    start -> visited = 1;
    int close_id;
    for (int i = 0; i < num_cities - 1; i++) {
        close_id = find_closest_unvisited_city(city_ll, start -> id);
        end = get_city_by_id(city_ll, close_id);
        end -> visited = 1;
        total_distance += distance_between_cities(city_ll, start -> id, close_id);
        printf("%d -> %d\n", start -> id, close_id);
        start = end;
    }
    // loop through the number of cities. find the closest city to the current_city
    // use the helper find_closest_unvisited_city
    // mark that closest city as visited, add the distance between the cities to the total_distance
    // print "id1 -> id2\n", representing the travel from id1 to id2
    // update current_city to the city we just travelled to

    // return the total distance
    return total_distance; // replace this
}

