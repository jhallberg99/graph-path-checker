#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "graph.h"
#include "array_1d.h"
#include "dlist.h"

#define MAXNODENAME 40

/*
 * Implementation of a graph for the "Datastructures and algorithms" courses
 * at the Department of Computing Science, Umea University.
 *
 *
 * Authors: Jacob Hållberg (ens19jbg@cs.umu.se) &
 *          Jesper Hållberg (id20jhg@cs.umu.se)
 *
 * Version information:
 *   2021-03-22: v1.0, first public version.
 */

// ===========INTERNAL DATA TYPES============

struct graph {
    array_1d *nodeArray;
    int nodeAmount;
};

struct node {
    char name[MAXNODENAME+1];
    dlist *neighbours;
    bool seen;
};

// =================== NODE COMPARISON FUNCTION ======================

/**
 * nodes_are_equal() - Check whether two nodes are equal.
 * @n1: Pointer to node 1.
 * @n2: Pointer to node 2.
 *
 * Returns: true if the nodes are considered equal, otherwise false.
 *
 */
bool nodes_are_equal(const node *n1, const node *n2) {
    // Compare names of nodes.
    return strncmp(n1->name, n2->name, MAXNODENAME) == 0;
}

// =================== INTERNAL FUNCTION IMPLEMENTATIONS ======================

/**
 * graph_empty() - Create an empty graph.
 * @max_nodes: The maximum number of nodes the gEraph can hold.
 *
 * Returns: A pointer to the new graph.
 */
graph *graph_empty(int max_nodes) {
    // Set index range.
    int lo = 0;
    int hi = max_nodes;
	// Allocate the graph header.
	graph *g = calloc(1, sizeof(graph));
	// Create the array to hold the graph nodes.
	g->nodeArray = array_1d_create(lo, hi, NULL);
    // Set the counter of nodes in the graph to 0.
    g->nodeAmount = 0;

	return g;
}

/**
 * graph_is_empty() - Check if a graph is empty, i.e. has no nodes.
 * @g: Graph to check.
 *
 * Returns: True if graph is empty, otherwise false.
 */
bool graph_is_empty(const graph *g) {
    return g->nodeAmount == 0;
}

/**
 * graph_insert_node() - Inserts a node with the given name into the graph.
 * @g: Graph to manipulate.
 * @s: Node name.
 *
 * Creates a new node with a copy of the given name and puts it into
 * the graph.
 *
 * Returns: The modified graph.
 */
graph *graph_insert_node(graph *g, const char *s) {
    //Allocate the node structure.
    node *source = malloc(sizeof(node));
    //Copy the name into the node structure.
    strncpy(source->name, s, MAXNODENAME);
    //Insert the node into the array at the lowest available index.
    array_1d_set_value(g->nodeArray, source, g->nodeAmount);
    //Increase the counter of the amount of nodes.
    g->nodeAmount++;
    //Create the list of neighbours and set a pointer to it
    //in the node structure.
    source->neighbours = dlist_empty(NULL);

    return g;
}

/**
 * graph_find_node() - Find a node stored in the graph.
 * @g: Graph to manipulate.
 * @s: Node identifier, e.g. a char *.
 *
 * Returns: A pointer to the found node, or NULL.
 */
node *graph_find_node(const graph *g, const char *s) {

    // Iterate through the array. Return first match.
    for(int i = 0; i < g->nodeAmount; i++) {
        //Inspect the node.
        node *source = array_1d_inspect_value(g->nodeArray, i);
        // Check if the node name matches the requested node name.
        if (strncmp(source->name, s, MAXNODENAME) == 0) {
            // If yes, return the corresponding node.
            return source;
        }
    }

    // If no match found. Return NULL.
    return NULL;
}

/**
 * graph_node_is_seen() - Return the seen status for a node.
 * @g: Graph storing the node.
 * @n: Node in the graph to return seen status for.
 *
 * Returns: The seen status for the node.
 */
bool graph_node_is_seen(const graph *g, const node *n) {
    return n->seen;
}

/**
 * graph_node_set_seen() - Set the seen status for a node.
 * @g: Graph storing the node.
 * @n: Node in the graph to set seen status for.
 * @s: Status to set.
 *
 * Returns: The modified graph.
 */
graph *graph_node_set_seen(graph *g, node *n, bool seen) {
    n->seen = seen;

    return g;
}

/**
 * graph_reset_seen() - Reset the seen status on all nodes in the graph.
 * @g: Graph to modify.
 *
 * Returns: The modified graph.
 */
graph *graph_reset_seen(graph *g) {
    // Iterate through the array.
    for(int i = 0; i < g->nodeAmount; i++) {
        // Inspect the node.
        node *source = array_1d_inspect_value(g->nodeArray, i);
        // Set the seen status of the node to false.
        source->seen = false;
    }

    return g;
}

/**
 * graph_insert_edge() - Insert an edge into the graph.
 * @g: Graph to manipulate.
 * @n1: Source node (pointer) for the edge.
 * @n2: Destination node (pointer) for the edge.
 *
 * NOTE: Undefined unless both nodes are already in the graph.
 *
 * Returns: The modified graph.
 */
graph *graph_insert_edge(graph *g, node *n1, node *n2) {
    // Insert n2 into the neighbour list in the n1 node structure.
    dlist_insert(n1->neighbours, n2, dlist_first(n1->neighbours));

    return g;
}


/**
 * graph_neighbours() - Return a list of neighbour nodes.
 * @g: Graph to inspect.
 * @n: Node to get neighbours for.
 *
 * Returns: A pointer to a list of nodes. Note: The list must be
 * dlist_kill()-ed after use.
 */
dlist *graph_neighbours(const graph *g, const node *n) {
    // Create copy of neighbours so the copy can be killed after use.
    dlist *copyOfList = dlist_empty(NULL);
    // Iterate through the list and insert each element to the copy.
    dlist_pos pos = dlist_first(n->neighbours);
    while(!dlist_is_end(n->neighbours, pos)){

        dlist_insert(copyOfList, dlist_inspect(n->neighbours, pos), dlist_first(copyOfList));

        pos = dlist_next(n->neighbours, pos);
    }

    return copyOfList;
}

/**
 * graph_kill() - Destroy a given graph.
 * @g: Graph to destroy.
 *
 * Return all dynamic memory used by the graph.
 *
 * Returns: Nothing.
 */
void graph_kill(graph *g) {
    // Iterate through the array.
    for(int i = 0; i < g->nodeAmount; i++) {
        printf("nodeAmount: %d  i: %d\n", g->nodeAmount, i);

        //Inspect the node.
        node *source = array_1d_inspect_value(g->nodeArray, i);
        //Kill the list for the neighbours
        dlist_kill(source->neighbours);
        //Free the source structure.
        free(source);
    }

    // Kill what's left of the array...
	array_1d_kill(g->nodeArray);
	// ...and the graph.
	free(g);
}
