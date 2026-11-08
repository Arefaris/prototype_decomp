// The searches and insertions of the om library's trees whose objects have a tree node and a name (the attributes,
// methods and properties of a class description, the strips of a mixer). The code is the library's red-black tree
// code compiled for each kind of object; names guessed.
#ifndef OM_TREESEARCH_H
#define OM_TREESEARCH_H

#include "code/om/name.h"
#include "code/om/tree.h"

namespace om
{
	// The object that has the tree node
	template<class T> static __forceinline T* ObjectOfNode(TreeNode* node)
	{
		T* result;
		if (node != 0)
		{
			result = reinterpret_cast<T*>(reinterpret_cast<char*>(node) - reinterpret_cast<unsigned int>(&static_cast<T*>(0)->node));
		}
		else
		{
			result = 0;
		}
		return result;
	}

	// The order of two names: before, equal, behind
	static __forceinline int CompareNames(const ClassName& first, const ClassName& second)
	{
		if (first.key < second.key)
		{
			return -1;
		}
		if (first.key > second.key)
		{
			return 1;
		}
		return 0;
	}

	template<class T> T* TreeHead::FindByClassName(const ClassName* name)
	{
		TreeNode* found = root;
		while (found != &nil)
		{
			T* other = ObjectOfNode<T>(found);
			int difference = CompareNames(*name, other->name);
			if (difference < 0)
			{
				found = found->left;
			}
			else if (difference > 0)
			{
				found = found->right;
			}
			else
			{
				TreeNode* before = Previous(found);
				while (before != 0)
				{
					T* earlier = ObjectOfNode<T>(before);
					if (CompareNames(*name, earlier->name) != 0)
					{
						break;
					}
					found = before;
					before = Previous(before);
				}
				return ObjectOfNode<T>(found);
			}
		}
		return 0;
	}

	template<class T> bool TreeHead::InsertByClassName(T* object)
	{
		TreeNode* inserted = object != 0 ? &object->node : 0;
		TreeNode* parent = &nil;
		TreeNode* current = root;
		if (current != &nil)
		{
			do
			{
				parent = current;
				T* other = ObjectOfNode<T>(current);
				int difference = CompareNames(object->name, other->name);
				if (difference < 0)
				{
					current = current->left;
				}
				else if (difference > 0)
				{
					current = current->right;
				}
				else
				{
					return false;
				}
			}
			while (current != &nil);
		}
		inserted->parent = parent;
		if (parent == &nil)
		{
			root = inserted;
		}
		else
		{
			T* other = ObjectOfNode<T>(parent);
			int difference = CompareNames(object->name, other->name);
			if (difference < 0)
			{
				parent->left = inserted;
			}
			else if (difference > 0)
			{
				parent->right = inserted;
			}
			else
			{
				return false;
			}
		}
		inserted->left = &nil;
		inserted->right = &nil;
		inserted->color = 1;
		TreeNode* fixed = inserted;
		while (fixed != root && fixed->parent->color == 1)
		{
			if (fixed->parent == fixed->parent->parent->left)
			{
				TreeNode* uncle = fixed->parent->parent->right;
				if (uncle->color == 1)
				{
					fixed->parent->color = 0;
					uncle->color = 0;
					fixed->parent->parent->color = 1;
					fixed = fixed->parent->parent;
				}
				else
				{
					if (fixed == fixed->parent->right)
					{
						fixed = fixed->parent;
						RotateLeft(fixed);
					}
					fixed->parent->color = 0;
					fixed->parent->parent->color = 1;
					RotateRight(fixed->parent->parent);
				}
			}
			else
			{
				TreeNode* uncle = fixed->parent->parent->left;
				if (uncle->color == 1)
				{
					fixed->parent->color = 0;
					uncle->color = 0;
					fixed->parent->parent->color = 1;
					fixed = fixed->parent->parent;
				}
				else
				{
					if (fixed == fixed->parent->left)
					{
						fixed = fixed->parent;
						RotateRight(fixed);
					}
					fixed->parent->color = 0;
					fixed->parent->parent->color = 1;
					RotateLeft(fixed->parent->parent);
				}
			}
		}
		root->color = 0;
		return true;
	}
}

#endif
