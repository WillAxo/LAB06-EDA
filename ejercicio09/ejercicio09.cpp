#include <iostream>
#include <queue>
using namespace std;

enum COLOR { RED, BLACK };

class Node {
public:
    int val;
    COLOR color;
    Node *left, *right, *parent;

    Node(int val) {
        this->val = val;
        parent = left = right = nullptr;
        color = RED;
    }

    Node* uncle() {
        if (parent == nullptr || parent->parent == nullptr)
            return nullptr;

        if (parent->isOnLeft())
            return parent->parent->right;
        else
            return parent->parent->left;
    }

    bool isOnLeft() { return this == parent->left; }

    Node* sibling() {
        if (parent == nullptr)
            return nullptr;

        if (isOnLeft())
            return parent->right;

        return parent->left;
    }

    void moveDown(Node* nParent) {
        if (parent != nullptr) {
            if (isOnLeft()) {
                parent->left = nParent;
            } else {
                parent->right = nParent;
            }
        }
        if (nParent != nullptr) {
            nParent->parent = parent;
        }
        parent = nParent;
    }

    bool hasRedChild() {
        return (left != nullptr && left->color == RED) ||
               (right != nullptr && right->color == RED);
    }
};

class RBTree {
private:
    Node* root;

    void leftRotate(Node* x) {
        Node* nParent = x->right;
        if (x == root)
            root = nParent;

        x->moveDown(nParent);
        x->right = nParent->left;
        if (nParent->left != nullptr)
            nParent->left->parent = x;

        nParent->left = x;
    }

    void rightRotate(Node* x) {
        Node* nParent = x->left;
        if (x == root)
            root = nParent;

        x->moveDown(nParent);
        x->left = nParent->right;
        if (nParent->right != nullptr)
            nParent->right->parent = x;

        nParent->right = x;
    }

    void swapColors(Node* x1, Node* x2) {
        COLOR temp = x1->color;
        x1->color = x2->color;
        x2->color = temp;
    }

    void swapValues(Node* u, Node* v) {
        int temp = u->val;
        u->val = v->val;
        v->val = temp;
    }

    void fixRedRed(Node* x) {
        if (x == root) {
            x->color = BLACK;
            return;
        }

        Node* p = x->parent;
        Node* g = p->parent;
        Node* u = x->uncle();

        if (p->color != BLACK) {
            if (u != nullptr && u->color == RED) {
                p->color = BLACK;
                u->color = BLACK;
                g->color = RED;
                fixRedRed(g);
            } else {
                if (p->isOnLeft()) {
                    if (x->isOnLeft()) {
                        swapColors(p, g);
                    } else {
                        leftRotate(p);
                        swapColors(x, g);
                    }
                    rightRotate(g);
                } else {
                    if (x->isOnLeft()) {
                        rightRotate(p);
                        swapColors(x, g);
                    } else {
                        swapColors(p, g);
                    }
                    leftRotate(g);
                }
            }
        }
    }

    Node* successor(Node* x) {
        Node* temp = x->right;
        while (temp->left != nullptr)
            temp = temp->left;
        return temp;
    }

    Node* BSTreplace(Node* x) {
        if (x->left != nullptr && x->right != nullptr)
            return successor(x);

        if (x->left == nullptr && x->right == nullptr)
            return nullptr;

        if (x->left != nullptr)
            return x->left;
        else
            return x->right;
    }

    void deleteNode(Node* v) {
        Node* u = BSTreplace(v);
        bool uvBlack = ((u == nullptr || u->color == BLACK) && (v->color == BLACK));
        Node* p = v->parent;

        if (u == nullptr) {
            if (v == root) {
                root = nullptr;
            } else {
                if (uvBlack) {
                    fixDoubleBlack(v);
                } else {
                    if (v->sibling() != nullptr)
                        v->sibling()->color = RED;
                }

                if (v->isOnLeft()) {
                    p->left = nullptr;
                } else {
                    p->right = nullptr;
                }
            }
            delete v;
            return;
        }

        if (v->left == nullptr || v->right == nullptr) {
            if (v == root) {
                v->val = u->val;
                v->left = v->right = nullptr;
                delete u;
            } else {
                if (v->isOnLeft()) {
                    p->left = u;
                } else {
                    p->right = u;
                }
                u->parent = p;
                delete v;
                if (uvBlack) {
                    fixDoubleBlack(u);
                } else {
                    u->color = BLACK;
                }
            }
            return;
        }

        swapValues(u, v);
        deleteNode(u);
    }

    void fixDoubleBlack(Node* x) {
        if (x == root)
            return;

        Node* p = x->parent;
        Node* s = x->sibling();

        if (s == nullptr) {
            fixDoubleBlack(p);
        } else {
            if (s->color == RED) {
                p->color = RED;
                s->color = BLACK;
                if (s->isOnLeft()) {
                    rightRotate(p);
                } else {
                    leftRotate(p);
                }
                fixDoubleBlack(x);
            } else {
                if (s->hasRedChild()) {
                    if (s->left != nullptr && s->left->color == RED) {
                        if (s->isOnLeft()) {
                            s->left->color = s->color;
                            s->color = p->color;
                            rightRotate(p);
                        } else {
                            rightRotate(s);
                            s->color = p->color;
                            leftRotate(p);
                        }
                    } else {
                        if (s->isOnLeft()) {
                            leftRotate(s);
                            s->color = p->color;
                            rightRotate(p);
                        } else {
                            s->right->color = s->color;
                            s->color = p->color;
                            leftRotate(p);
                        }
                    }
                    p->color = BLACK;
                } else {
                    s->color = RED;
                    if (p->color == BLACK)
                        fixDoubleBlack(p);
                    else
                        p->color = BLACK;
                }
            }
        }
    }

    void inOrder(Node* x) {
        if (x == nullptr)
            return;
        inOrder(x->left);
        cout << x->val << " ";
        inOrder(x->right);
    }

public:
    RBTree() { root = nullptr; }

    void insert(int data) {
        Node* n = new Node(data);
        if (root == nullptr) {
            n->color = BLACK;
            root = n;
        } else {
            Node* temp = root;
            Node* p = nullptr;
            while (temp != nullptr) {
                p = temp;
                if (n->val < temp->val)
                    temp = temp->left;
                else
                    temp = temp->right;
            }
            n->parent = p;
            if (n->val < p->val)
                p->left = n;
            else
                p->right = n;

            fixRedRed(n);
        }
    }

    void deleteByVal(int data) {
        if (root == nullptr)
            return;

        Node* temp = root;
        while (temp != nullptr) {
            if (data == temp->val)
                break;
            if (data < temp->val)
                temp = temp->left;
            else
                temp = temp->right;
        }

        if (temp == nullptr) {
            cout << "Valor no encontrado." << endl;
            return;
        }
        deleteNode(temp);
    }

    void printInOrder() {
        cout << "Inorden: ";
        inOrder(root);
        cout << endl;
    }

    void printLevelOrder() {
        if (root == nullptr) return;
        queue<Node*> q;
        q.push(root);
        cout << "Por Niveles: ";
        while (!q.empty()) {
            Node* curr = q.front();
            q.pop();
            cout << curr->val << (curr->color == RED ? "(R) " : "(B) ");
            if (curr->left != nullptr) q.push(curr->left);
            if (curr->right != nullptr) q.push(curr->right);
        }
        cout << endl;
    }
};

int main() {
    RBTree tree;
    tree.insert(10);
    tree.insert(20);
    tree.insert(30);
    tree.insert(15);
    tree.insert(25);
    tree.insert(22);

    cout << "Arbol original:" << endl;
    tree.printInOrder();
    tree.printLevelOrder();

    cout << "\nEliminando 22..." << endl;
    tree.deleteByVal(22);

    tree.printInOrder();
    tree.printLevelOrder();

    return 0;
}
