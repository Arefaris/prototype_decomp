// The red-black insertion the om library's registries are compiled with (the same code for every kind of object): the
// traits of the kind say where the object's tree node is and how two objects are ordered (names guessed). A macro, and
// not a function: the insertion matches only as the body of the TreeHead member itself.
#ifndef OM_TREEINSERT_H
#define OM_TREEINSERT_H

#include "code/om/tree.h"

#define OM_INSERT_INTO_TREE(Traits, object) \
	om::TreeNode* inserted = object != 0 ? Traits::NodeOf(object) : 0; \
	om::TreeNode* parent = &nil; \
	om::TreeNode* current = root; \
	if (current != &nil) \
	{ \
		do \
		{ \
			parent = current; \
			int difference = Traits::Compare(object, Traits::ObjectOf(current)); \
			if (difference < 0) \
			{ \
				current = current->left; \
			} \
			else if (difference > 0) \
			{ \
				current = current->right; \
			} \
			else \
			{ \
				return false; \
			} \
		} \
		while (current != &nil); \
	} \
	inserted->parent = parent; \
	if (parent == &nil) \
	{ \
		root = inserted; \
	} \
	else \
	{ \
		int difference = Traits::CompareAtLeaf(object, Traits::ObjectOf(parent)); \
		if (difference < 0) \
		{ \
			parent->left = inserted; \
		} \
		else if (difference > 0) \
		{ \
			parent->right = inserted; \
		} \
		else \
		{ \
			return false; \
		} \
	} \
	inserted->left = &nil; \
	inserted->right = &nil; \
	inserted->color = 1; \
	om::TreeNode* fixed = inserted; \
	while (fixed != root && fixed->parent->color == 1) \
	{ \
		if (fixed->parent == fixed->parent->parent->left) \
		{ \
			om::TreeNode* uncle = fixed->parent->parent->right; \
			if (uncle->color == 1) \
			{ \
				fixed->parent->color = 0; \
				uncle->color = 0; \
				fixed->parent->parent->color = 1; \
				fixed = fixed->parent->parent; \
			} \
			else \
			{ \
				if (fixed == fixed->parent->right) \
				{ \
					fixed = fixed->parent; \
					RotateLeft(fixed); \
				} \
				fixed->parent->color = 0; \
				fixed->parent->parent->color = 1; \
				RotateRight(fixed->parent->parent); \
			} \
		} \
		else \
		{ \
			om::TreeNode* uncle = fixed->parent->parent->left; \
			if (uncle->color == 1) \
			{ \
				fixed->parent->color = 0; \
				uncle->color = 0; \
				fixed->parent->parent->color = 1; \
				fixed = fixed->parent->parent; \
			} \
			else \
			{ \
				if (fixed == fixed->parent->left) \
				{ \
					fixed = fixed->parent; \
					RotateRight(fixed); \
				} \
				fixed->parent->color = 0; \
				fixed->parent->parent->color = 1; \
				RotateLeft(fixed->parent->parent); \
			} \
		} \
	} \
	root->color = 0; \
	return true;

#endif
