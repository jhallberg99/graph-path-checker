#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>            // For isspace()
#include <stdbool.h>

#include "graph.h"
#include "queue.h"


#define BUFSIZE 100
#define MAXNODENAME 40

/*
 * The program reads a file containing nodes and edges and creates
 * a graph. Therafter it determines whether or not there is an edge from
 * two nodes based on the input from the user.
 * The program uses the graph interface in graph.h.
 *
 * Authors: Jacob Hållberg (ens19jbg@cs.umu.se) &
 *          Jesper Hållberg (id20jhg@cs.umu.se)
 *
 * Version information:
 *   2021-03-22: v1.0, first public version.
 *   2021-03-30: v1.1, Initialized indicator in main to contain null-characters
 *                     to make sure the program detects if the input file is
 *                     incorrectly specified.
 */

/*
 * find_path() - Examines if a path exists from a source node to a destination
 * node.
 * @g: Graph to be examined.
 * @src: Source node.
 * @dest: Destination node.
 *
 * Returns: True if there is a path otherwise false.
 */
bool find_path(graph *g, node *src, node *dest) {

    graph_reset_seen(g);
    // If the nodes are equal there is a path.
    if (nodes_are_equal(src, dest)) {
        return true;
    }

    // Create a queue to keep track the neighbours to visit next.
    queue *q = queue_empty(NULL);
    // Create a pointer to recieve the list of neighbours.
    dlist *neighbours;

    // Insert source node to the queue and set it as visited.
    q = queue_enqueue(q, src);
    g = graph_node_set_seen(g, src, true);

    // As long as there is an node in the queue, add its neighbours and examine
    // if the destination node is found among them.
    while (!queue_is_empty(q)) {
        node *tempNode = queue_front(q);
        q = queue_dequeue(q);
        neighbours = graph_neighbours(g, tempNode);

        // Iterate all neighbours to find the destination node.
        dlist_pos dpos = dlist_first(neighbours);
        while (!dlist_is_end(neighbours, dpos)) {
            // Make sure whether neighbour has been visited or not
            if (!graph_node_is_seen(g, dlist_inspect(neighbours, dpos))) {
                //  Then check if it is the destination node.
                if (nodes_are_equal(dlist_inspect(neighbours, dpos), dest)) {
                    // Path to destination node is found, kill list, queue and return true.
                    queue_kill(q);
                    dlist_kill(neighbours);
                    return true;
                }
                // If the neighbour is not the destination node, add it to the queue.
                graph_node_set_seen(g, dlist_inspect(neighbours, dpos), true);
                queue_enqueue(q, dlist_inspect(neighbours, dpos));
            }
            // Set the position of the list to next.
            dpos = dlist_next(neighbours, dpos);
        }
        // Kill the current neighour list.
        dlist_kill(neighbours);
    }

    // There is not a path from the source node to the destination node,
    // kill the queue and then return false.
    queue_kill(q);
    return false;
}

/*
 *
 *
 *
 * Returns: The position of first non-whitespace character or -1 if only
 * white-space is found.
 */
int first_non_white_space(const char *s) {
    int i = 0; // Start at first char.
    // Advance until we hit EOL as long as we're loooking at white-space.
    while (s[i] && isspace(s[i])) {
            i++;
    }
    if (s[i]) {
            return i; // Return position of found a non-white-space char.
    } else {
            return -1; // Return fail.
    }
}

/* Return true if s only contains whitespace */
bool line_is_blank(const char *s) {
    // Line is blank if it only contained white-space chars.
    return first_non_white_space(s) < 0;
}

/* Return true if s is a comment line, i.e. first non-whitespc char is '#' */
bool line_is_comment(const char *s) {
    int i = first_non_white_space(s);
    return (i >= 0 && s[i] == '#');
}

int main(int argc, char **argv) {
    // Check if there is an input parameter.
    if(argc != 2) {
        fprintf(stderr, "Input must be one file.\n");
        // Program exits if there was no input parameter.
        return EXIT_FAILURE;
    }

    //Open the file to be read only.
    FILE *filePtr;
    filePtr = fopen(argv[1], "r");
    //Check if the file could be opened correctly.
    if(filePtr == NULL) {
        fprintf(stderr, "Couldn’t open input file %s\n", argv[1]);
        // Program exits if the file pointer returns NULL.
        return EXIT_FAILURE;
    }

    char line[BUFSIZE];
    char node1[MAXNODENAME+1];
    char node2[MAXNODENAME+1];
    char indicator[2] = {'\0', '\0'};
    graph *g;
    int match;
    int edgeAmount = 0;

    // Read a line at a time from the input file until EOF
    while (fgets(line, BUFSIZE, filePtr) != NULL) {
        if (line_is_blank(line) || line_is_comment(line)) {
            // Ignore blank lines and comment lines.
            continue;
        }

        // Read each relevant line of the file
        match = sscanf(line, "%40s %40s %1s", node1, node2, indicator);

        // Set the maximum amount of nodes to double that of the number of edges.
        if (match == 1 && isdigit(node1[0]) != 0) {
            edgeAmount = node1[0] - '0';

            g = graph_empty(2 * edgeAmount);
        }
        // If the line contains exactly two nodes and the total number of edges has
        // been read from the file, create a node matching the name found in the file.
        else if (match > 1 && edgeAmount != 0 && (indicator[0] == '#' || indicator[0] == '\0')) {
            if (graph_find_node(g, node1) == NULL) {
                graph_insert_node(g, node1);
            }
            if (graph_find_node(g, node2) == NULL) {
                graph_insert_node(g, node2);
            }

            // Insert an edge from the first to the second node.
            graph_insert_edge(g, graph_find_node(g, node1), graph_find_node(g, node2));
        }
        // If two node names appear before the total number of edges the file is inkorrekt
        else {
            fprintf(stderr, "Error! Incorrect specification of input file.\n");
            return EXIT_FAILURE;
        }
    }



    //Close file
    if(fclose(filePtr)) {
        fprintf(stderr, "Failed to close file");
        return EXIT_FAILURE;
    }

    // Request two nodes to find a path between if the user has not typed quit yet.
    bool quit = false;
    do {
        printf("Enter origin and destination (quit to exit): ");
        fgets(line, BUFSIZE, stdin);
        match = sscanf(line, "%40s %40s", node1, node2);

        printf("Första input: %s   Andra input: %s\n", node1, node2);

        // Get pointer to the nodes containing the name typed by the user.
        node *src = graph_find_node(g, node1);
        node *dst = graph_find_node(g, node2);

        // Check if the user typed quit.
        if(match == 1 && strncmp(node1, "quit", MAXNODENAME) == 0){
            quit = true;
        }
        // Check that the node names are valid and can be found in the graph.
        else if(match == 2 && src != NULL && dst != NULL){
            // Check whether there is a path or not.
            if (find_path(g, src, dst)) {
                printf("There is a path from %s to %s.\n\n", node1, node2);
            }
            else {
                printf("There is no path from %s to %s.\n\n", node1, node2);
            }
        }
        // Print error message if the user entered invalid node names.
        else{
            printf("\nError: Invalid origin or destination!\n\n");
        }

    } while(!quit);

    // Exit the program and free the allocated memory in the graph.
    printf("Normal exit.\n");
    graph_kill(g);

    return 0;
}
