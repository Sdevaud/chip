#ifndef NODE_H_INCLUDED
#define NODE_H_INCLUDED

#include <defs.h>

#ifdef __cplusplus
extern "C" {
#endif

#define NODE_DATALEN 52

typedef struct node_t node_t;

/**
 * @brief Defines a node.
 * @note **Do not remove** any fields from this structure.
 */
// this struc have 4*3+52=64 bytes
struct node_t {
    /** @brief Node ID. */
    unsigned id;

    /** @brief The next node. */
    node_t* next;

    /** @brief The previous node. */
    node_t* prev;

    // we move the table at the end for have all the information 
    // in one cache line of 32 bytes
    /** @brief Node data. */
    // 52 bytes
    char data[NODE_DATALEN];
};
/*
The cache misses are mainly caused by the fact that the Gecko board's OpenRISC OR1300 processor uses 32-byte cache lines, while our `node_t` structure occupies 64 bytes.

In the original structure layout, the two fields accessed by `node_count()`, `id` and `next`, are located in different 32-byte cache lines. Therefore, accessing both fields may require two cache-line loads, resulting in two cache misses per node.

By rearranging the structure fields, for example by moving the `char` array to the end, we can place `id` and `next` within the same cache line. This reduces the number of cache-line loads required to access these fields from two to one.

Since `char` has an alignment requirement of only 1 byte, moving the array to the end does not introduce additional padding in our structure. This optimization improves spatial locality without changing the total size of `node_t`.
*/

/**
 * @brief Initializes the nodes randomly.
 *
 * @param nodes
 * @param log2n
 */
void nodes_init(node_t* nodes, size_t log2n);

/**
 * @brief Initializes a single node.
 *
 * @param node
 * @param id
 * @param data
 */
void node_init(node_t* node, uint32_t id, const char* data);

/**
 * @brief Connects two nodes together.
 *
 * @param first
 * @param second
 */
void node_connect(node_t* first, node_t* second);

/**
 * @brief Counts the nodes, starting from `node`.
 *
 * @param node
 * @return uint32_t
 */
uint32_t node_count(node_t* node);

#ifdef __cplusplus
}
#endif

#endif /* NODE_H_INCLUDED */
