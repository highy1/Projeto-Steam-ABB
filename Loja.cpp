#include "Loja.h"
#include <iostream>

using namespace std;

#include "Biblioteca.h"
#include <iostream>

using namespace std;

Loja::Loja() {
	root = nullptr;

	jogo GTA;
	GTA.titulo = "Grand Theft Auto V";
	GTA.genero = "Acao/Mundo Aberto";
	GTA.preco = 100;
	GTA.codigo = 182346;

	inserir(GTA);

	jogo Minecraft;
	Minecraft.titulo = "Minecraft";
	Minecraft.preco = 80;
	Minecraft.genero = "Sandbox";
	Minecraft.codigo = 317865;

	inserir(Minecraft);

	jogo Witcher3;
	Witcher3.titulo = "The Witcher 3: Wild Hunt";
	Witcher3.genero = "RPG/Mundo Aberto";
	Witcher3.preco = 90;
	Witcher3.codigo = 458921;

	inserir(Witcher3);

	jogo CounterStrike;
	CounterStrike.titulo = "Counter-Strike";
	CounterStrike.genero = "Tiro/FPS";
	CounterStrike.preco = 50;
	CounterStrike.codigo = 673204;

	inserir(CounterStrike);

	jogo ResidentEvil4;
	ResidentEvil4.titulo = "Resident Evil 4";
	ResidentEvil4.genero = "Survival Horror";
	ResidentEvil4.preco = 110;
	ResidentEvil4.codigo = 821345;

	inserir(ResidentEvil4);

	jogo TheLastOfUs;
	TheLastOfUs.titulo = "The Last of Us";
	TheLastOfUs.genero = "Acao/Aventura";
	TheLastOfUs.preco = 130;
	TheLastOfUs.codigo = 994512;

	inserir(TheLastOfUs);

	jogo GodOfWar;
	GodOfWar.titulo = "God of War";
	GodOfWar.genero = "Acao/Aventura";
	GodOfWar.preco = 120;
	GodOfWar.codigo = 112873;

	inserir(GodOfWar);

	jogo MortalKombatI;
	MortalKombatI.titulo = "Mortal Kombat I";
	MortalKombatI.genero = "Luta";
	MortalKombatI.preco = 100;
	MortalKombatI.codigo = 226190;

	inserir(MortalKombatI);

	jogo EldenRing;
	EldenRing.titulo = "Elden Ring";
	EldenRing.genero = "RPG/Acao";
	EldenRing.preco = 130;
	EldenRing.codigo = 339457;

	inserir(EldenRing);

	jogo SilentHill2;
	SilentHill2.titulo = "Silent Hill 2";
	SilentHill2.genero = "Survival Horror";
	SilentHill2.preco = 90;
	SilentHill2.codigo = 501289;

	inserir(SilentHill2);
}

bool Loja::empty() {
	return root == nullptr;
}

void Loja::search(int c, jogo*& ptr) {
	search(c, ptr, root);
}

void Loja::search(int cod, jogo*& ptr, jogo* t) {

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

void Loja::reembolsar(jogo j, Biblioteca& b) {
	inserir(j);
	b.remove(j);
	b.addfunds(j.preco);
}

bool Loja::comprar(jogo j, Biblioteca& b) {
	b.insert(j);
	b.spendfunds(j.preco);
	return comprar(j, root);
}

bool Loja::comprar(jogo j, jogo*& t) {

	if (t == nullptr) {
		return false;
	}
	else {

		if (t->codigo > j.codigo) {
			return comprar(j, t->esquerda);
		}
		else if (t->codigo < j.codigo) {
			return comprar(j, t->direita);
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

				comprar(*succ, t->direita);

			}

			return true;

		}

	}

}

void Loja::displayLoja() {
	displayLoja(root);
}

void Loja::displayLoja(jogo* t) {

	if (t != nullptr) {

		displayLoja(t->esquerda);
		displayGame(t);
		cout << "\n\n";
		displayLoja(t->direita);

	}

}

void Loja::displayGame(jogo* j) {

	cout << "Titulo: " << j->titulo << endl;
	cout << "Genero: " << j->genero << endl;
	cout << "Preco pago: " << j->preco << endl;
	cout << "Codigo: " << j->codigo << endl;

}

bool Loja::searchbycod(int c) {
	return searchbycod(c, root);
}

bool Loja::searchbycod(int cod, jogo* t) {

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

void Loja::inserir(jogo j) {
	inserir(j, root);
}

void Loja::inserir(jogo j, jogo*& t) {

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
			inserir(j, t->esquerda);
		}
		else {
			inserir(j, t->direita);
		}

	}

}

void Loja::clear() {
	clear(root);
}

void Loja::clear(jogo*& t) {

	if (t != nullptr) {
		clear(t->esquerda);
		clear(t->direita);
		delete t;
		t = nullptr;
	}

}

Loja::~Loja() {
	clear();
}
