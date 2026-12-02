#include "dispatcher.h"
#include "numbers.h"

#include <assert.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

static size_t align_up(size_t n, size_t alignment) {
    return (n + alignment - 1) / alignment * alignment;
}

bool create_dispatcher(Dispatcher* dispatcher) {
    assert(dispatcher);

    // Set everything to zero at the start to avoid state variables pointing to garbage memory.
    // This ensures everything is zeroed regardless of how the caller creates the dispatcher.
    memset(dispatcher, 0, sizeof *dispatcher);

    return true;
}

bool subscribe_to_dispatches(Dispatcher* dispatcher, void* user_data, SubscriptionFn subscription_fn) {
    assert(dispatcher);

    if (dispatcher->subscription_count >= MAX_SUBSCRIPTIONS) {
        return false;
    }

    Subscription subscription = {};
    subscription.user_data = user_data;
    subscription.fn = subscription_fn;

    dispatcher->subscriptions[dispatcher->subscription_count] = subscription;
    dispatcher->subscription_count++;

    return true;
}

bool unsubscribe_from_dispatches(Dispatcher* dispatcher, void* user_data, SubscriptionFn subscription_fn) {
    for (u32 i = 0; i < dispatcher->subscription_count; ++i) {
        Subscription* subscription = &dispatcher->subscriptions[i];
        if (subscription->user_data != user_data || subscription->fn != subscription_fn) {
            continue;
        }
        if (i != dispatcher->subscription_count - 1) {
            dispatcher->subscriptions[i] = dispatcher->subscriptions[dispatcher->subscription_count - 1];
        }
        dispatcher->subscription_count--;
        return true;
    }
    return false;
}

void send_dispatch(Dispatcher* dispatcher, u32 dispatch_group, u32 dispatch_type, void* dispatch) {
    for (u32 i = 0; i < dispatcher->subscription_count; ++i) {
        Subscription* subscription = &dispatcher->subscriptions[i];
        subscription->fn(subscription->user_data, dispatch_group, dispatch_type, dispatch);
    }
}

bool queue_dispatch(Dispatcher* dispatcher, u32 dispatch_group, u32 dispatch_type, size_t dispatch_size, void* dispatch) {
    assert(dispatcher);
    assert(dispatch_group);
    assert(dispatch_type);
    assert(dispatch || dispatch_size == 0); // Not all dispatches are guaranteed to have storage.

    // Get the aligned size of the item to store in the queue (metadata + dispatch)
    size_t queue_item_size = align_up(sizeof(DispatchMetadata) + dispatch_size, DISPATCH_QUEUE_ALIGNMENT);

    // Make sure the dispatch can fit at the end of the queue.
    if (queue_item_size > DISPATCH_QUEUE_SIZE - dispatcher->queue_head) {
        return false; // The dispatch does not fit in the queue.
    }

    // Get a pointer to the current queue item.
    u8* queue_item = &dispatcher->queues[dispatcher->queue_index][dispatcher->queue_head];

    // Store the metadata (first part of the queue item).
    auto dispatch_metadata = (DispatchMetadata*) queue_item;
    dispatch_metadata->group = dispatch_group;
    dispatch_metadata->type = dispatch_type;
    dispatch_metadata->size = (u32) dispatch_size;

    // Copy the dispatch into the memory after the metadata (second part of the queue item).
    if (dispatch_size > 0) {
        memcpy(queue_item + sizeof(DispatchMetadata), dispatch, dispatch_size);
    }

    // Advance to the next queue item.
    dispatcher->queue_head += queue_item_size;
    dispatcher->queue_item_count++;

    return true;
}

void update_dispatch_queue(Dispatcher* dispatcher) {
    if (dispatcher->queue_item_count == 0) {
        return;
    }

    // Get a pointer to and state of the current queue.
    u8* queue = dispatcher->queues[dispatcher->queue_index];
    u32 queue_item_count = dispatcher->queue_item_count;

    // Advance to the next queue so events queued *during* callbacks are preserved for the next update.
    dispatcher->queue_index = (dispatcher->queue_index + 1) % 2;
    dispatcher->queue_head = 0;
    dispatcher->queue_item_count = 0;

    // Iterate over the queue and send dispatches to subscribers.
    size_t queue_iterator = 0;
    for (u32 i = 0; i < queue_item_count; ++i) {
        u8* queue_item = &queue[queue_iterator];

        // Get the metadata for the dispatch (first part of the queue item).
        auto dispatch_metadata = (DispatchMetadata*) queue_item;

        // Get the dispatch (second part of the queue item).
        void* dispatch = nullptr; // Not all dispatches are guaranteed to have storage.
        if (dispatch_metadata->size > 0) {
            dispatch = queue_item + sizeof(DispatchMetadata);
        }

        // Send the dispatch to all subscribers.
        for (u32 j = 0; j < dispatcher->subscription_count; ++j) {
            Subscription* subscription = &dispatcher->subscriptions[j];
            subscription->fn(subscription->user_data, dispatch_metadata->group, dispatch_metadata->type, dispatch);
        }

        // Advance to the next item.
        size_t queue_item_size = align_up(sizeof(DispatchMetadata) + dispatch_metadata->size, DISPATCH_QUEUE_ALIGNMENT);
        queue_iterator += queue_item_size;
    }
}
