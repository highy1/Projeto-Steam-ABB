#include "Biblioteca.h"
#include "Loja.h"
#include <iostream>

using namespace std;

int main() {

	Loja loja;
	Biblioteca bib;
	int s1 = 0;
	int s2 = 0;
	int s3 = 0;

	while (true) {
		cout << "\n\n";
		cout << "====================== BIBLIOTECA DE JOGOS COM MENU INTERATIVO ======================" << endl;
		cout << "1. Para abrir sua biblioteca" << endl;
		cout << "2. Para abrir a loja" << endl;
		cout << "3. Para encerrar o programa" << endl;

		cin >> s1;

		switch (s1) {

		case 1: {
			bool  bibaberta = 1;
			while (bibaberta) {
				cout << "\n\n";
				cout << "======================= SUA BIBLIOTECA =======================" << endl;
				cout << "SEUS JOGOS: \n" << endl;
				bib.displayBib();
				cout << endl;
				cout << "1. Para mostrar informacoes de um jogo" << endl;
				cout << "2. Para reembolsar um jogo" << endl;
				cout << "3. Para imprimir ABB" << endl;
				cout << "4. Para sair da biblioteca" << endl;

				cin >> s2;

				switch (s2) {
				case 1: {
					if (bib.empty()) {
						cout << "Nao e possivel mostrar informacoes de um jogo pois sua biblioteca esta vazia!" << endl;
					}
					else {
						int cod = 0;
						cout << "Insira o codigo do jogo que as infos serao exibidas: ";
						cin >> cod;
						cout << endl;

						bib.searchndisplay(cod);
					}
					break;
				}

				case 2: {
					if (bib.empty()) {
						cout << "Nao ha jogos para reembolsar!" << endl;
					}
					else {
						jogo* temp;
						int cod = 0;
						cout << "Insira o codigo do jogo a ser reembolsado: ";
						cin >> cod;
						cout << endl;
						bib.search(cod, temp);

						if (temp == nullptr) {
							cout << "Jogo de codigo (" << cod << ") nao foi encontrado na sua biblioteca!" << endl;
						}
						else {
							loja.reembolsar(*temp, bib);
							cout << "Jogo reembolsado com sucesso!" << endl;
						}
					}
					break;
				}

				case 3:

					if (bib.empty()) {
						cout << "ARVORE VAZIA" << endl;
					}
					else {
						bib.imprimirArvore();
					}
					break;

				case 4: bibaberta = false; break;

				default: cout << "Insira um valor valido!" << endl;
					break;

				}

			}
			break;
		}

		case 2: {
			bool lojaaberta = 1;
			while (lojaaberta) {
				cout << "\n\n";
				cout << "===================== LOJA =====================" << endl;
				loja.displayLoja();
				cout << "\n\n";
				cout << "Seu saldo e de: " << bib.balance() << endl;
				cout << "1. Para comprar um jogo" << endl;
				cout << "2. Para introduzir um jogo novo a loja" << endl;
				cout << "3. Para adicionar fundos a sua carteira" << endl;
				cout << "4. Para sair da loja" << endl;

				cin >> s3;

				switch (s3) {
				case 1: {
					jogo* j;
					int cod;
					cout << "Insira o codigo do jogo que quer comprar: ";
					cin >> cod;
					cout << endl;
					loja.search(cod, j);

					if (j == nullptr) {
						cout << "Nao existe um jogo com este codigo na loja!" << endl;
					}
					else {
						if (bib.balance() >= j->preco) {
							loja.comprar(*j, bib);
							cout << "Compra realizada com sucesso!" << endl;
						}
						else {
							cout << "Nao foi possivel realizar a compra, pois voce nao tem saldo suficiente!" << endl;
						}
					}
					break;
				}

				case 2: {
					jogo nj;

					cout << "Insira o titulo do novo jogo: ";
					cin.ignore();
					getline(cin, nj.titulo);
					cout << endl;

					cout << "Insira o genero do novo jogo: ";
					getline(cin, nj.genero);
					cout << endl;

					cout << "Insira o preco do novo jogo: ";
					cin >> nj.preco;
					cout << endl;

					bool codexiste = 1;
					bool digito6 = 1;

					while (codexiste || digito6) {
						digito6 = true;
						cout << "Insira o codigo de 6 digitos do novo jogo: ";
						cin >> nj.codigo;
						cout << endl;

						codexiste = loja.searchbycod(nj.codigo);

						if (codexiste) {
							cout << "Esse codigo ja existe! Insira um outro." << endl;
						}

						if (nj.codigo < 100000 || nj.codigo >= 1000000) {
							cout << "O codigo deve conter 6 digitos!" << endl;
						}
						else {
							digito6 = false;
						}
					}

					loja.inserir(nj);
					break;
				}

				case 3: {
					int qtd;
					cout << "Insira a quantia a ser adicionada a sua carteira: ";
					cin >> qtd;
					cout << endl;

					bib.addfunds(qtd);
					break;
				}

				case 4:
					lojaaberta = false;
					break;

				}

			}

			break;
		}

		case 3:
			cout << "Encerrando programa..." << endl;
			return 0;
			break;

		default:
			cout << "Insira uma entrada valida!" << endl;
			break;

		}


	}

}