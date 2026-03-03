#pragma once

typedef struct {
    int    id;
    char   name[128];
    char   country[64];
    double latitude;
    double longitude;
} AdhanCity;

/* Open the cities database */
void adhan_location_init(const char *db_path);

/* Close the database */
void adhan_location_close(void);

/* Search cities by name prefix. Returns number of results found. */
int adhan_location_search(const char *query, AdhanCity *results, int max_results);

/* Get a city by its ID. Returns 1 on success, 0 if not found. */
int adhan_location_get(int city_id, AdhanCity *out);
