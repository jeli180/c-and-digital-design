[![Review Assignment Due Date](https://classroom.github.com/assets/deadline-readme-button-22041afd0340ce965d47ae6ef1cefeee28c7c493a6346c4f15d667ab976d596c.svg)](https://classroom.github.com/a/ejuNfROX)
# HW12: Travelling Salesperson Problem

## Background

The travelling salesperson problem is a problem that, given a list of cities and their locations, what is the shortest route possible that a salesperson could take to visit them all.

<I>This assignment will use a simplified variation of this problem, solving it with the Nearest Neighbor algorithm. Unfortunately, this will not yield the shortest route possible, and the route will change by starting point. However, the original problem is "np-hard", meaning it is a very hard problem to complete effectively.</I>

## Concepts Review

### Linked List

A linked list is a data structure where each element of the list holds it's data but also points to the next element. When passing a linked list, simply pass the pointer to the first element (the "head"), and then you can iterate through the rest of the list by repeatedly calling `node->next`, which gets you the next element in the linked list.

![image of a linked list](ll.png "Linked List Review")

### File IO

Files in C are represented by `FILE *` pointers. These are obtained by calling `fopen` with a filename and mode. This mode can be `r` if you want to pass the file to fread, fscanf, etc, or `w` if you want to use fprintf, for example. There are numerous other more advanced modes that are not needed for this assignment. 

In this assignment, you will only be reading from a file, so only `r` mode is needed. Once a file is opened, it has a "pointer" that stores the current location being read from. This is distinct from a pointer variable, which stores an address in memory. When you read from a file, any data that is read is "consumed" and the read pointer will then read the data immediately after that data on the next read call. In this fashion, the read pointer moves along the data in the file as it is read.

## Learning Objectives
1. Practice creating and using linked lists to store and update data
2. Use File IO to read data from a "database"
3. Use structs to store and modify data in an efficient manner

## What you need to do

You need to implement six functions in the `tsp.c` file:
- `struct city *get_city_by_id(struct city *city_ll, int target_id);`
    - Inputs: `city_ll` linked list of cities, `target_id` city struct to find
    - This function should return the city struct from the linked list based on the `target_id`.
    - Iterate through the linked list until a city with `target_id` is found. Stop looping and return a pointer to this city struct.
- `float distance_between_cities(struct city *city_ll, int city1_id, int city2_id);`
    - Inputs: `city_ll` linked list of cities, `city1` ID of the first city, `city2` ID of the second city 
    - This function should find the distance between two cities. Use the `get_city_by_id` function to translate the IDs into the city structs.
    - Use `sqrt((x1 - x2)^2 + (y1 - y2)^2)` to compute the distance.
- `void free_city_list(struct city *city_ll);`
    - Inputs: `city_ll` linked list of cities
    - This function should free the linked list storing the cities. 
- `struct city *read_cities(char *filename, int num_cities);`
    - Inputs: `filename` the file name of the database to read from, `num_cities` the number of cities that will be in the database
    - This function should read cities from the database at `filename`. There will be `num_cities` total cities in this database.
    - The cities are in the format `id x y`. They will need to be read into a singly-linked linked list. This list should use the `struct city` provided in `tsp.h`. 
    - Return: the first element of the linked list.
- `int find_closest_unvisited_city(struct city *city_ll, int target_id);`
    - Inputs: `city_ll` linked list of cities generated in `read_cities` ,`target_id` ID fo the city to find the closest city to
    - This function should utilize the `distance_between_cities` function.
        - Loop through all cities in the linked list. Ignore a city that matches target_id (the distance to this will be 0).
        - Keep track of the closest city found so far (with ID and distance). 
        - If a closer city is found <B>and the city's visited varable is False</B>, update both `closest_id` and `closest_dist`.
    - When the entire list has been iterated through, return the ID of the closest city.
    - If no unvisited city was found, the `closest_id` variable should not have been updated, so the function should return -1.
- `float print_city_path(struct city *city_ll, int num_cities, int start_city_id);`
    - Inputs: `city_ll` linked list of cities, `num_cities` number of cities in the linked list, `start_city_id` the city ID to start searching from
    - This is the function that actually traverses the path between the cities.
    - Process:
        - First, mark the starting city as visited. Translate the ID to the struct using `get_city_by_id`. Update visited to true.
        - Then, looping through `num_cities`, find the closest not-yet-visited city to the starting city using `find_closest_unvisited_city`.
        - "Travel" to this city: update `current_city` to this city's ID, add the distance to `total_distance` (with `distance_between_cities`), and print the path taken in the format `id1 -> id2\n`.
            - For example, if we went from city 3 to 5, print `3 -> 5\n`.
        - When all cities have been visited, print `total_distance: .2f\n`.

## Makefile Commands

- `all`: makes hw12 binary
- `testall`: runs all tests
- `testN`: runs the nth test (n: 1 - 4).
- `memory`: runs all tests, checking for memory leaks
- `memN`: runs the nth test, checking memory leaks (n: 1-4).
- `clean`: cleans all machine-generated files from the folder (program output, binaries, compiled C files (.o), etc)
