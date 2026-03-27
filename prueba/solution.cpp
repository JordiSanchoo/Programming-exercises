#include <iostream>
#include <sstream>
#include <vector>
#include <cstddef>
using namespace std;
typedef unsigned int nat;

class Llista {
  // Llista doblement encadenada, no circular i amb fantasma.

  public:
    Llista();
    // Pre: True
    // Post: El p.i. és una llista buida.

    Llista(const vector<int> &v);
    // Pre: True
    // Post: El p.i. conté els elements de v amb el mateix ordre.

    ~Llista();
    // Post: Destrueix els elements del p.i.

    nat longitud() const;
    // Pre: True
    // Post: Retorna el nombre d’elements del p.i.

    void mostra() const;
    // Pre: True
    // Post: Mostra el p.i. pel canal estàndard de sortida.

    void mostra_invertida() const;
    // Pre: True
    // Post: Mostra el p.i. en ordre invers pel canal estàndard de sortida.

    void ordena();
    // Pre: True
    // Post: S’han ordenat eficientment els elements del p.i. de major a menor
    // Cal indicar el cost temporal i també dels mètodes auxiliars, raonant-los.

  private:
    struct node {
      int info;  // Informació del node
      node *seg; // Punter al següent element
      node *ant; // Punter a l’anterior element
    };
    node *_prim; // Punter a l’element fantasma
    node *_ult;  // Punter a l’últim element
    nat _long;   // Nombre d’elements

    // Aquí va l’especificació dels mètodes privats addicionals

    node* merge_sort(node* head);
    node* merge(node* left, node* right);
    node* split(node* head);
};

void Llista::ordena() {
  if (_prim->seg != _prim && _prim->seg->seg != _prim) {
    _prim->seg = merge_sort(_prim->seg);
    node* p = _prim->seg;
    while (p->seg != _prim) {
      p->seg->ant = p;
      p = p->seg;
    }
    p->seg = _prim;
    _prim->ant = p;
  }
}

Llista::node* Llista::merge_sort(node* head) {
  if (head == _prim || head->seg == _prim) return head;

  node* middle = split(head);
  node* left = merge_sort(head);
  node* right = merge_sort(middle);

  return merge(left, right);
}

Llista::node* Llista::merge(node* left, node* right) {
  node dummy;
  node* tail = &dummy;

  while (left != _prim && right != _prim) {
    if (left->info > right->info) {
      tail->seg = left;
      left = left->seg;
    } else {
      tail->seg = right;
      right = right->seg;
    }
    tail->seg->ant = tail;
    tail = tail->seg;
  }

  tail->seg = (left != _prim) ? left : right;
  tail->seg->ant = tail;

  while (tail->seg != _prim) {
    tail = tail->seg;
  }

  return dummy.seg;
}

Llista::node* Llista::split(node* head) {
  node* fast = head->seg;
  node* slow = head;

  while (fast != _prim && fast->seg != _prim) {
    fast = fast->seg->seg;
    slow = slow->seg;
  }

  node* middle = slow->seg;
  slow->seg = _prim;
  _prim->ant = slow;

  return middle;
}

