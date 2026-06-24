#ifndef BIBLIOTECA_H
#define BIBLIOTECA_H

#include "Jogo.h"

class Biblioteca {
private:
	jogo* root;

	int wallet;

	void search(int cod, jogo*& ptr, jogo* t);

	void insert(jogo j, jogo*& t);

	bool remove(jogo j, jogo*& t);

	void displayBib(jogo* t);

	bool searchbycod(int c, jogo* t);

	void searchndisplay(int c, jogo* t);

	void imprimirArvore(jogo* t, int p);

	void clear(jogo*& t);

public:

	Biblioteca();

	~Biblioteca();

	bool empty();

	void search(int cod, jogo*& ptr);

	void insert(jogo j);

	bool remove(jogo j);

	void displayBib();

	void displayGame(jogo* j);

	int balance();

	void addfunds(int x);

	void spendfunds(int x);

	bool searchbycod(int cod);

	void searchndisplay(int c);

	void imprimirArvore();

	void clear();

};

#endif