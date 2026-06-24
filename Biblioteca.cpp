#include "Biblioteca.h"
#include <iostream>

using namespace std;

Biblioteca::Biblioteca() {
	root = nullptr;
	wallet = 0;
}

bool Biblioteca::empty() {
	return root == nullptr;
}

void Biblioteca::search(int c, jogo*& ptr) {
	search(c, ptr, root);
}

void Biblioteca::search(int cod, jogo*& ptr, jogo* t) {

	if (t == nullptr) {
		ptr = nullptr;
	}
	else {

		if (t->codigo > cod) {
			search(cod, ptr, t->esquerda);
		}
		else if (t->codigo < cod) {
			search(cod, ptr, t->direita);
		}
		else {
			ptr = t;
		}

	}

}

void Biblioteca::insert(jogo j) {
	insert(j, root);
}

void Biblioteca::insert(jogo j, jogo*& t) {

	if (t == nullptr) {
		t = new jogo;
		t->titulo = j.titulo;
		t->genero = j.genero;
		t->preco = j.preco;
		t->codigo = j.codigo;
		t->esquerda = t->direita = nullptr;
	}
	else {

		if (t->codigo > j.codigo) {
			insert(j, t->esquerda);
		}
		else {
			insert(j, t->direita);
		}

	}

}

bool Biblioteca::remove(jogo j) {
	return remove(j, root);
}

bool Biblioteca::remove(jogo j, jogo*& t) {

	if (t == nullptr) {
		return false;
	}
	else {

		if (t->codigo > j.codigo) {
			return remove(j, t->esquerda);
		}
		else if (t->codigo < j.codigo) {
			return remove(j, t->direita);
		}
		else {
			
			if (t->esquerda == nullptr && t->direita == nullptr) {
				jogo* del = t;
				t = nullptr;
				delete del;
			}
			else if (t->direita == nullptr) {
				jogo* del = t;
				t = t->esquerda;
				delete del;
			}
			else if (t->esquerda == nullptr) {
				jogo* del = t;
				t = t->direita;
				delete del;
			}
			else {

				jogo* succ = t->direita;

				while (succ->esquerda != nullptr) {
					succ = succ->esquerda;
				}

				t->titulo = succ->titulo;
				t->genero = succ->genero;
				t->preco = succ->preco;
				t->codigo = succ->codigo;

				remove(*succ, t->direita);

			}

			return true;

		}

	}

}

void Biblioteca::displayBib() {
	if (empty()) {
		cout << "Sua biblioteca esta vazia!" << endl;
	}
	else {
		displayBib(root);
	}
}

void Biblioteca::displayBib(jogo* t) {

	if (t != nullptr) {

		displayBib(t->esquerda);
		cout << "Jogo: " << t->titulo << endl;
		cout << "Codigo: " << t->codigo << endl;
		cout << "\n\n";
		displayBib(t->direita);

	}

}

void Biblioteca::displayGame(jogo* j) {

	cout << "Titulo: " << j->titulo << endl;
	cout << "Genero: " << j->genero << endl;
	cout << "Preco pago: " << j->preco << endl;
	cout << "Codigo: " << j->codigo << endl;

}

int Biblioteca::balance() {
	return wallet;
}

void Biblioteca::spendfunds(int x) {
	wallet = wallet - x;
}

void Biblioteca::addfunds(int x) {
	wallet = wallet + x;
}

bool Biblioteca::searchbycod(int c) {
	return searchbycod(c, root);
}

bool Biblioteca::searchbycod(int cod, jogo* t) {

	if (t == nullptr) {
		return false;
	}
	else {

		if (t->codigo > cod) {
			return searchbycod(cod, t->esquerda);
		}
		else if (t->codigo < cod) {
			return searchbycod(cod, t->direita);
		}
		else {
			return true;
		}

	}

}

void Biblioteca::searchndisplay(int cod) {

	searchndisplay(cod, root);
}

void Biblioteca::searchndisplay(int c, jogo* t) {

	if (t == nullptr) {

		cout << "\nO jogo de codigo: " << c << " nao foi encontrado na sua biblioteca!" << endl;

	}
	else {

		if (t->codigo > c) {
			 searchndisplay(c, t->esquerda);
		}
		else if (t->codigo < c) {
			 searchndisplay(c, t->direita);
		}
		else {
			displayGame(t);
		}

	}

}

void Biblioteca::imprimirArvore() {
	imprimirArvore(root, 0);
}

void Biblioteca::imprimirArvore(jogo* nodo, int profundidade) {
	if (nodo == nullptr) return;

	imprimirArvore(nodo->direita, profundidade + 1);

	cout << string(profundidade * 4, ' ')
		<< nodo->titulo
		<< endl;

	imprimirArvore(nodo->esquerda, profundidade + 1);
}

void Biblioteca::clear() {
	clear(root);
}

void Biblioteca::clear(jogo*& t) {

	if (t != nullptr) {
		clear(t->esquerda);
		clear(t->direita);
		delete t;
		t = nullptr;
	}

}

Biblioteca::~Biblioteca() {
	clear();
}
