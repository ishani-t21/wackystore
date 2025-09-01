/**
 * Assignment 1 - The Wacky Store
 *
 * Please read the comments below carefully, they describe your task in detail.
 *
 * There are also additional notes and clarifications on Quercus.
 *
 * Any clarifications and corrections will be posted to Piazza so please keep an
 * eye on the forum!
 *
 * Unauthorized distribution or posting is strictly prohibited. You must seek
 * approval from course staff before uploading and sharing with others.
 */

// No additional imports are allowed. You can make helper functions if you wish.
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 1024

typedef struct ItemNode ItemNode;
struct ItemNode {
    char name[MAX_NAME_LENGTH];
    int count;
    ItemNode* next;
};

typedef struct Customer Customer;
struct Customer {
    char name[MAX_NAME_LENGTH];
    ItemNode* cart;
};

typedef struct CheckoutLaneNode CheckoutLaneNode;
struct CheckoutLaneNode {
    Customer* customer;

    CheckoutLaneNode* front;
    CheckoutLaneNode* back;
};

typedef struct CheckoutLane CheckoutLane;
struct CheckoutLane {
    CheckoutLaneNode* first;
    CheckoutLaneNode* last;
};

/**
 * Function: new_item_node
 * -----------------------
 * Allocate a new ItemNode. Allocation must be done manually (with malloc or
 * calloc). Initialize all variables using the arguments provided. Assume that
 * count will always be greater than 0.
 */
ItemNode* new_item_node(char* name, int count) {
    ItemNode *new_it_node = (ItemNode*)malloc(sizeof(ItemNode));
	
	if (new_it_node != NULL) {
		strcpy(new_it_node->name, name);
		new_it_node->count = count;
		new_it_node->next = NULL;
		
		return new_it_node;
	}
	else {
		free(new_it_node);
	}
    return NULL;
}

/**
 * Function: new_customer
 * ----------------------
 * Allocate a new Customer. Allocation must be done manually (with malloc or
 * calloc). Initialize all variables using the arguments provided.
 */
Customer* new_customer(char* name) {
    Customer *new_custom = (Customer*)malloc(sizeof(Customer));
	
	if (new_custom != NULL) {
		strcpy(new_custom->name, name);
		new_custom->cart = NULL;
		
		return new_custom;
	}
	else {
		free(new_custom);
	}
    return NULL;
}

/**
 * Function: free_customer
 * -----------------------
 * Release all memory associated with a Customer back to the system. This
 * includes any items they may have had in their cart.
 */
void free_customer(Customer* customer) {
    if (customer != NULL) {
		ItemNode* curr = NULL;
		ItemNode* temporary = NULL;
		
		curr = customer->cart;
		
		while(curr != NULL) {
			temporary = curr->next;
			free(curr);
			curr = temporary;
		}
		free(customer);
	}
}

/**
 * Function: open_new_checkout_line
 * --------------------------------
 * Allocate a new empty checkout lane. Allocation must be done manually (with
 * malloc or calloc).
 */
CheckoutLane* open_new_checkout_line() {
    CheckoutLane *new_lane = (CheckoutLane*)malloc(sizeof(CheckoutLane));
	
	if (new_lane != NULL) {
		new_lane->first = NULL;
		new_lane->last = NULL;
		
		return new_lane;
	}
	
	else {
		free(new_lane);
	}
    return NULL;
}

/**
 * Function: new_checkout_node
 * ---------------------------
 * Allocate a new CheckoutLaneNode. Allocation must be done manually (with
 * malloc or calloc). Initialize all variables using the arguments provided. Do
 * not allocate a new customer; instead copy the existing reference over.
 */
CheckoutLaneNode* new_checkout_node(Customer* customer) {
    if (customer != NULL) {
		CheckoutLaneNode *new_lane_node = (CheckoutLaneNode*)malloc(sizeof(CheckoutLaneNode));
		
		if (new_lane_node != NULL) {
			new_lane_node->customer = customer;
			new_lane_node->front = NULL;
			new_lane_node->back = NULL;
			return new_lane_node;
		}
		else {
			free(new_lane_node);
            return NULL;
		}
	}
	return NULL;
}

/**
 * Function: add_item_to_cart
 * --------------------------
 * Add an item to a customer's cart, given its name and amount.
 *
 * If the given amount is 0 or less, do nothing.
 *
 * IMPORTANT: The items in a customer's cart should always be arranged in
 * lexicographically smallest order based on the item names. Consider the use of
 * the ASCII strcmp() function from <string.h>.
 *
 * No two ItemNodes in a customer's cart can have the same name.
 * If the customer already has an ItemNode with the same item name in their
 * cart, increase the node's count by the given amount instead.
 */
void add_item_to_cart(Customer* customer, char* item_name, int amount) {
    if (customer == NULL || item_name == NULL || amount <= 0) {
		return;
	}
	
	ItemNode *new_item = new_item_node(item_name, amount);
	
	if (customer->cart == NULL) {
        customer->cart = new_item;
        return;
    }
	
	ItemNode* item = NULL;
    ItemNode* pre = NULL;
	
	item = customer->cart;
	
	while (item != NULL && strcmp(item->name, item_name) < 0) {
        pre = item;
        item = item->next;
    }
	
	if (item != NULL && strcmp(item->name, item_name) == 0) {
        item->count += amount;
        free(new_item);
    } 
	
	else {
		new_item->next = item;
        if (pre == NULL) {
            customer->cart = new_item;
        }
		else {
            pre->next = new_item;
        }
    }
}

/**
 * Function: remove_item_from_cart
 * -------------------------------
 * Attempt to reduce the quantity of an item in a customer's cart, given its
 * name and amount.
 *
 * If no ItemNode in the customer's cart match the given item name, or the
 * amount given is <= 0, do nothing.
 *
 * If the quantity is reduced to a value less than or equal to 0, remove the
 * ItemNode from the customer's cart. This means you will need to do memory
 * cleanup as well.
 */
void remove_item_from_cart(Customer* customer, char* item_name, int amount) {
    if (customer != NULL && item_name != NULL) {
		if (amount > 0 && customer->cart != NULL) {
			ItemNode *trav = customer->cart;
			ItemNode *prev = NULL;
			
			while (trav != NULL) {
				if (strcmp(trav->name, item_name) == 0) {
					if (trav->count > amount) {
						trav->count -= amount;
					}
					else {
						if (prev == NULL) {
							customer->cart = trav->next;
						} 
						else {
							prev->next = trav->next;
						}
						free(trav);
					}
					break;
				}
				prev = trav;
				trav = trav->next;
			}
		}
	}
}

/**
 * Function: total_number_of_items
 * -------------------------------
 * Count the total number of items in a customer's cart by summing all ItemNodes
 * and their associated quantities.
 */
int total_number_of_items(Customer* customer) {
    if (customer != NULL) {
		ItemNode *trav = customer->cart;
		int total_items = 0;
		
		while (trav != NULL) {
			total_items += trav->count;
			trav = trav->next;
		}
		
		return total_items;
	}
	
	return -1;
}

/**
 * Function: queue
 * ---------------
 * A customer has finished shopping and wishes to checkout. Add the given
 * customer to the end of the given checkout lane.
 */
void queue(Customer* customer, CheckoutLane* lane) {
    if (customer != NULL && lane != NULL) {
		CheckoutLaneNode *new_lane_node = new_checkout_node(customer);
		if (new_lane_node != NULL) {
			if (lane->first == NULL) {
				lane->first = new_lane_node;
				lane->last = new_lane_node;
			}
			else {
				lane->last->back = new_lane_node;
				new_lane_node->front = lane->last;
				lane->last = new_lane_node;
			}
		}
		else {
			free(new_lane_node);
		}
	}
}

/**
 * Function: process
 * -----------------
 * Serve the customer at the head of the checkout lane and return the
 * total_number_of_items() the customer had in their cart.
 *
 * The customer leaves the store after being processed. Therefore, you must also
 * free any memory associated with them.
 *
 * If this function is called on an empty lane, return 0.
 */
int process(CheckoutLane* lane) {
    if (lane->first != NULL) {
        CheckoutLaneNode* processed_customer_node = lane->first;
        Customer* customer = processed_customer_node->customer;

        int items = total_number_of_items(customer);
		
		if (lane->first != lane->last) {
			lane->first = processed_customer_node->back;
			lane->first->front = NULL;
		}
		else {
			lane->first = NULL;
			lane->last = NULL;
		}

        free_customer(customer);
        free(processed_customer_node);

        return items;
    }

    return 0;
}

/**
 * Function: balance_lanes
 * -----------------------
 * Move a single customer from the end of the most busy checkout lane to the end
 * of the least busy checkout lane.
 *
 * Busyness is defined as the total number of customers in a checkout lane.
 *
 * If multiple lanes have the same busyness, select the lane that comes first in
 * the CheckoutLane* array.
 *
 * If the difference between the MAX and MIN checkout lanes is <= 1, do nothing.
 *
 * If there are less than 2 lanes, do nothing.
 *
 * Return true if and only if a customer was moved; otherwise false.
 */
bool balance_lanes(CheckoutLane* lanes[], int number_of_lanes) {
    if (lanes != NULL && number_of_lanes >= 2) {
		int max_custom = -1, min_custom = 2147483647;
		int busy_id = -1, low_busy_id = -1;
		
		for (int lane = 0; lane < number_of_lanes; lane++) {
			int customers = 0;
			
			CheckoutLaneNode* curr = lanes[lane]->first;
			
			while (curr != NULL) {
				customers += 1;
				curr = curr->back;
			}
			
			if (customers > max_custom) {
				max_custom = customers;
				busy_id = lane;
			}
			if (customers < min_custom) {
				min_custom = customers;
				low_busy_id = lane;
			}
		}
		
		if ((max_custom - min_custom) <= 1) {
			return false;
		}
		
		if (lanes[busy_id]->last != NULL) {
			CheckoutLaneNode* last_node = lanes[busy_id]->last;
			Customer* custom = last_node->customer;
			
			if (custom != NULL) {
				queue(custom, lanes[low_busy_id]);
				lanes[busy_id]->last = last_node->front;
				lanes[busy_id]->last->back = NULL;
            }
			else {
                lanes[busy_id]->first = NULL;
            }
			free(last_node);
			return true;
		}
	}
	
    return false;
}

/**
 * Function: process_all_lanes
 * ---------------------------
 * Given an array of CheckoutLane*, process() each CheckoutLane a single time
 * and return the the sum of the result.
 */
int process_all_lanes(CheckoutLane* lanes[], int number_of_lanes) {
    if (lanes != NULL && number_of_lanes > 0) {
		int sum_items = 0;
		
		for (int lane = 0; lane < number_of_lanes; lane++) {
			sum_items += process(lanes[lane]);
		}

		return sum_items;
	}
    return 0;
}

/**
 * Function: close_store
 * ---------------------
 * It's closing time. Given an array of CheckoutLane*, free all memory
 * associated with them. Any customers still left in the queue is kicked out and
 * also freed from memory.
 */
void close_store(CheckoutLane* lanes[], int number_of_lanes) {
    if (lanes != NULL && number_of_lanes > 0) {
		for (int lane = 0; lane < number_of_lanes; lane++) {
			CheckoutLaneNode* curr = lanes[lane]->first;
			
			while (curr != NULL) {
				CheckoutLaneNode* next = curr->back;
				free_customer(curr->customer);
				free(curr);
				curr = next;
			}
			
			lanes[lane]->first = NULL;
			lanes[lane]->last = NULL;
			free(lanes[lane]);
		}
	}
}
