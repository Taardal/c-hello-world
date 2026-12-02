#ifndef DISPATCHER_H
#define DISPATCHER_H

#include "numbers.h"
#include <assert.h>
#include <stddef.h>

/// The maximum number of active subscriptions for a dispatcher.  
static constexpr u32 MAX_SUBSCRIPTIONS = 32;

/// The size of a dispatcher's queue (in bytes).
static constexpr u32 DISPATCH_QUEUE_SIZE = 1024;

/// The alignment a dispatcher's queue must adhere to.
static constexpr size_t DISPATCH_QUEUE_ALIGNMENT = alignof(max_align_t);

/**
 * @brief Function signature for subscribing to and receiving dispatches.
 */
typedef void (*SubscriptionFn)(void* user_data, u32 dispatch_group, u32 dispatch_type, void* dispatch);

/**
 * @brief A single subscription that will receive dispatches. 
 */
typedef struct {
    void* user_data;
    SubscriptionFn fn;
} Subscription;

/**
 * @brief Metadata about a dispatch in the queue. 
 */
typedef struct {
    u32 group;
    u32 type;
    u32 size;
    u32 _padding; // Align as 16 bytes: 4 properties * (32 bits / 8) = 16 bytes 
} DispatchMetadata;

// Make sure the dispatch metadata has the correct alignment so it can be used in the dispatch queue.
static_assert(sizeof(DispatchMetadata) % DISPATCH_QUEUE_ALIGNMENT == 0);

/**
 * @brief The state of a dispatcher. 
 */
typedef struct {
   Subscription subscriptions[MAX_SUBSCRIPTIONS]; 
   u32 subscription_count;
   alignas(DISPATCH_QUEUE_ALIGNMENT) u8 queues[2][DISPATCH_QUEUE_SIZE];
   u32 queue_index;
   size_t queue_head;
   u32 queue_item_count;
} Dispatcher;

/**
 * @brief Create a dispatcher.
 *
 * @param[out] dispatcher The dispatcher to create.
 *
 * @return True if the dispatcher was created successfully.
 */
bool create_dispatcher(Dispatcher* dispatcher);

/**
 * @brief Subscribe to dispatches.
 *
 * @param[out] dispatcher The dispatcher to subscribe to. 
 * @param[in] user_data The user data pointer to pass along with dispatches.
 * @param[in] subscription_fn The function to invoke with dispatches.
 *
 * @return True if subscribed successfully.
 */
bool subscribe_to_dispatches(Dispatcher* dispatcher, void* user_data, SubscriptionFn subscription_fn);

/**
 * @brief Unsubscribe from dispatches.
 *
 * @param[out] dispatcher The dispatcher to unsubscribe from. 
 * @param[in] user_data The user data pointer that was passed along with dispatches.
 * @param[in] subscription_fn The function that was invoked with dispatches.
 *
 * @return True if unsubscribed successfully.
 */
bool unsubscribe_from_dispatches(Dispatcher* dispatcher, void* user_data, SubscriptionFn subscription_fn);

/**
 * @brief Send a dispatch to subscribers immediately.
 *
 * @param[out] dispatcher The dispatcher to trigger the dispatch on.
 * @param[in] dispatch_group The group the dispatch belongs to.
 * @param[in] dispatch_type The type of the dispatch.
 * @param[in] dispatch The dispatch.
 */
void send_dispatch(Dispatcher* dispatcher, u32 dispatch_group, u32 dispatch_type, void* dispatch);

/**
 * @brief Add a dispatch to the queue. Queued dispatches is sent to subscribers on the next update.
 *
 * @param[out] dispatcher The dispatcher whose queue the dispatch will be added.
 * @param[in] dispatch_group The group the dispatch belongs to.
 * @param[in] dispatch_type The type of the dispatch.
 * @param[in] dispatch_size The size of the dispatch.
 * @param[in] dispatch The dispatch.
 */
bool queue_dispatch(Dispatcher* dispatcher, u32 dispatch_group, u32 dispatch_type, size_t dispatch_size, void* dispatch);

/**
 * @brief Send all queued dispatches to subscribers, and clear the queue afterwards.
 *
 * @param[out] dispatcher The dispatcher whose queue to update.
 */
void update_dispatch_queue(Dispatcher* dispatcher);

#endif
