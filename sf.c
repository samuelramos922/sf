#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <mysql/mysql.h>

int main(int argc, char **argv)
{
    MYSQL *con;
    int count;
    int number_of_rows;
    char query[1000];
    MYSQL_RES *result;
    MYSQL_ROW row;

    printf("\nMySQL client version is: %s\n", mysql_get_client_info());

    con = mysql_init(NULL);

    if (con == NULL) { // Allocates memory and returns a pointer to MYSQL structure.
        fprintf(stderr, "mysql_init() failed.\n");
        exit(1);
    }

    // mysql_real_connect establishes a connection from your client to the database server
    // running on comp232.com. The parameters are con for connection, comp232.com
    // (or IP address), your user name, your password, the database id, followed by 0, NULL, 0.

    if (mysql_real_connect(con, "comp232.com", "class", "CSUCIcomp232$", "classicmodels", 0, NULL, 0) == NULL) {
        fprintf(stderr, "%s\n", mysql_error(con));
        mysql_close(con);
        exit(1);
    }
    printf("The connection is open.\n"); // The connection was successful.
    
    // Query 1: SELECT officeCode, city, state FROM offices;
    
    strcpy(query, "SELECT officeCode, city, state FROM offices");

    if (mysql_query(con, query) != 0) // mysql_query runs the query.
    {
        printf("Query failed.\n");
        printf("%s\n", mysql_error(con));
        exit(1);
    }

    result = mysql_store_result(con); // mysql_store_result returns buffered results from query.
    printf("Number of rows: %ld\n", (long) mysql_num_rows(result));

    // Testing commit to repoleaf
    count = 1;
    while((row = mysql_fetch_row(result)) != NULL) {
        printf("%2d. ", count);
        printf("officeCode = %s, ", row[0]);
        printf("city = %-15s, ", row[1]);
        printf("state = %s\n", row[2]);
        count = count + 1;
    }
    printf("\n\n");

    mysql_free_result(result); // mysql_free_result frees memory used by buffered results.
    
    
    // Query 2: Display employees
    strcpy(query, "SELECT firstname, lastname, jobtitle, email FROM employees ORDER BY firstname");
    
    if (mysql_query(con, query) != 0) // mysql_query runs the query
    {
        printf("Query failed.\n");
        printf("%s\n", mysql_error(con));
        exit(1);
    }
    
    result = mysql_store_result(con); // mysql_store_result returns buffered results from query.
    
    printf("Number of rows: %ld\n", (long) mysql_num_rows(result));

    count = 1;
    while((row = mysql_fetch_row(result)) != NULL) {
        printf("%2d. ", count);
        printf("%s ", row[0]);
        printf("%s, ", row[1]);
        printf("%s, ", row[2]);
        printf("%s\n", row[3]);
        count = count + 1;
    }
    
    printf("\n\n");
    
    mysql_free_result(result); // mysql_free_result frees memory used by buffered results.

    mysql_close(con); // mysql_close closes the connection to the server.

    printf("The connection is closed.\n");
}
