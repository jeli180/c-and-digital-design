#ifndef _TSP_H_
#define _TSP_H_

struct city
{
    int id;
    int x;
    int y;

    int visited;

    struct city *next;
};

int count_cities(char *filename);

struct city *get_city_by_id(struct city *city_ll, int target_id);
float distance_between_cities(struct city *city_ll, int city1_id, int city2_id);
void free_city_list(struct city *city_ll);
struct city *read_cities(char *filename, int num_cities);
int find_closest_unvisited_city(struct city *city_ll, int target_id);
float print_city_path(struct city *city_ll, int num_cities, int start_city_id);

#endif /* _TSP_H_ */