#include <stdio.h>
#include <stdlib.h>

#include "tsp.h"

int main(int argc, char **argv)
{
    if (argc != 3)
    {
        printf("usage: hw12 [city database] [starting city id]\n");
        return 1;
    }

    int num_cities = count_cities(argv[1]);

    struct city *city_ll = read_cities(argv[1], num_cities);
    float distance = print_city_path(city_ll, num_cities, atoi(argv[2]));
    free_city_list(city_ll);

    printf("total distance: %.2f\n", distance);

    return 0;
}
