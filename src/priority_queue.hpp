#ifndef SJTU_PRIORITY_QUEUE_HPP
#define SJTU_PRIORITY_QUEUE_HPP

#include <cstddef>
#include <functional>
#include "exceptions.hpp"

namespace sjtu {
/**
 * @brief a container like std::priority_queue which is a heap internal.
 * **Exception Safety**: The `Compare` operation might throw exceptions for certain data.
 * In such cases, any ongoing operation should be terminated, and the priority queue should be restored to its original state before the operation began.
 */
template<typename T, class Compare = std::less<T>>
class priority_queue {
public:
	struct Node {
		T val;
		Node *left;
		Node *right;
		int dist;
		Node(const T &v) : val(v), left(nullptr), right(nullptr), dist(1) {}
	};

	Node *root = nullptr;
	size_t sz = 0;
	Compare cmp;

	static int npl(Node *x) { return x ? x->dist : 0; }

	Node *merge_nodes(Node *a, Node *b) {
		if (!a) return b;
		if (!b) return a;
		bool ab;
		try {
			ab = cmp(a->val, b->val);
		} catch (...) {
			throw sjtu::runtime_error();
		}
		if (ab) { Node *tmp=a; a=b; b=tmp; }
		Node *newRight = merge_nodes(a->right, b);
		a->right = newRight;
		int dl = npl(a->left), dr = npl(a->right);
		if (dl < dr) { Node *tmp=a->left; a->left=a->right; a->right=tmp; int t=dl; dl=dr; dr=t; }
		a->dist = dr + 1;
		return a;
	}

	static void destroy(Node *x) {
		if (!x) return;
		destroy(x->left);
		destroy(x->right);
		delete x;
	}

	static Node *clone(Node *x) {
		if (!x) return nullptr;
		Node *p = new Node(x->val);
		p->left = clone(x->left);
		p->right = clone(x->right);
		p->dist = x->dist;
		return p;
	}

	/**
	 * @brief default constructor
	 */
	priority_queue() : root(nullptr), sz(0), cmp(Compare()) {}

	/**
	 * @brief copy constructor
	 * @param other the priority_queue to be copied
	 */
	priority_queue(const priority_queue &other) : root(nullptr), sz(0), cmp(Compare()) { if (other.root) root = clone(other.root); sz = other.sz; }

	/**
	 * @brief deconstructor
	 */
	~priority_queue() { destroy(root); root = nullptr; sz = 0; }

	/**
	 * @brief Assignment operator
	 * @param other the priority_queue to be assigned from
	 * @return a reference to this priority_queue after assignment
	 */
	priority_queue &operator=(const priority_queue &other) { if (this==&other) return *this; Node *newRoot=nullptr; try { if (other.root) newRoot = clone(other.root); } catch (...) { throw; } destroy(root); root=newRoot; sz=other.sz; return *this; }

	/**
	 * @brief get the top element of the priority queue.
	 * @return a reference of the top element.
	 * @throws container_is_empty if empty() returns true
	 */
	const T & top() const { if (!root) throw container_is_empty(); return root->val; }

	/**
	 * @brief push new element to the priority queue.
	 * @param e the element to be pushed
	 */
	void push(const T &e) { Node *node=nullptr; try { node = new Node(e); Node *newRoot = merge_nodes(root, node); root = newRoot; ++sz; } catch (const sjtu::runtime_error &) { if (node) delete node; throw; } catch (...) { if (node) delete node; throw; } }

	/**
	 * @brief delete the top element from the priority queue.
	 * @throws container_is_empty if empty() returns true
	 */
	void pop() { if (!root) throw container_is_empty(); Node *oldRoot=root; Node *L=oldRoot->left; Node *R=oldRoot->right; try { Node *newRoot = merge_nodes(L, R); root = newRoot; delete oldRoot; --sz; } catch (const sjtu::runtime_error &) { throw; } catch (...) { throw; } }

	/**
	 * @brief return the number of elements in the priority queue.
	 * @return the number of elements.
	 */
	size_t size() const { return sz; }

	/**
	 * @brief check if the container is empty.
	 * @return true if it is empty, false otherwise.
	 */
	bool empty() const { return sz==0; }

	/**
	 * @brief merge another priority_queue into this one.
	 * The other priority_queue will be cleared after merging.
	 * The complexity is at most O(logn).
	 * @param other the priority_queue to be merged.
	 */
	void merge(priority_queue &other) { if (this==&other || !other.root) return; try { Node *newRoot = merge_nodes(root, other.root); root = newRoot; sz += other.sz; other.root = nullptr; other.sz = 0; } catch (const sjtu::runtime_error &) { throw; } catch (...) { throw; } }
};

}

#endif