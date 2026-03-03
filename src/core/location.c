#include "location.h"

#include <sqlite3.h>
#include <stdio.h>
#include <string.h>

static sqlite3 *db = NULL;

void
adhan_location_init(const char *db_path)
{
    if (db != NULL)
        return;

    int rc = sqlite3_open_v2(db_path, &db, SQLITE_OPEN_READONLY, NULL);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "adhan_location_init: cannot open %s: %s\n",
                db_path, sqlite3_errmsg(db));
        sqlite3_close(db);
        db = NULL;
    }
}

void
adhan_location_close(void)
{
    if (db) {
        sqlite3_close(db);
        db = NULL;
    }
}

int
adhan_location_search(const char *query, AdhanCity *results, int max_results)
{
    if (!db || !query || !results || max_results <= 0)
        return 0;

    const char *sql =
        "SELECT c.id, c.name, co.name, c.latitude, c.longitude "
        "FROM cities c "
        "JOIN countries co ON c.country_id = co.id "
        "WHERE c.name LIKE ?1 "
        "ORDER BY c.name "
        "LIMIT ?2";

    sqlite3_stmt *stmt;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK)
        return 0;

    /* Build "%query%" pattern for contains matching */
    char pattern[256];
    snprintf(pattern, sizeof(pattern), "%%%s%%", query);

    sqlite3_bind_text(stmt, 1, pattern, -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 2, max_results);

    int count = 0;
    while (sqlite3_step(stmt) == SQLITE_ROW && count < max_results) {
        AdhanCity *city = &results[count];
        city->id = sqlite3_column_int(stmt, 0);

        const char *name = (const char *)sqlite3_column_text(stmt, 1);
        const char *country = (const char *)sqlite3_column_text(stmt, 2);
        snprintf(city->name, sizeof(city->name), "%s", name ? name : "");
        snprintf(city->country, sizeof(city->country), "%s", country ? country : "");

        city->latitude  = sqlite3_column_double(stmt, 3);
        city->longitude = sqlite3_column_double(stmt, 4);
        count++;
    }

    sqlite3_finalize(stmt);
    return count;
}

int
adhan_location_get(int city_id, AdhanCity *out)
{
    if (!db || !out)
        return 0;

    const char *sql =
        "SELECT c.id, c.name, co.name, c.latitude, c.longitude "
        "FROM cities c "
        "JOIN countries co ON c.country_id = co.id "
        "WHERE c.id = ?";

    sqlite3_stmt *stmt;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK)
        return 0;

    sqlite3_bind_int(stmt, 1, city_id);

    int found = 0;
    if (sqlite3_step(stmt) == SQLITE_ROW) {
        out->id = sqlite3_column_int(stmt, 0);

        const char *name = (const char *)sqlite3_column_text(stmt, 1);
        const char *country = (const char *)sqlite3_column_text(stmt, 2);
        snprintf(out->name, sizeof(out->name), "%s", name ? name : "");
        snprintf(out->country, sizeof(out->country), "%s", country ? country : "");

        out->latitude  = sqlite3_column_double(stmt, 3);
        out->longitude = sqlite3_column_double(stmt, 4);
        found = 1;
    }

    sqlite3_finalize(stmt);
    return found;
}
