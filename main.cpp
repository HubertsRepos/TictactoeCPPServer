#include <iostream>
#define _WINSOCK_DEPRECATED_NO_WARNINGS
#include <winsock2.h>
#pragma comment(lib, "ws2_32.lib")
#include <fstream>
#include <string>
#include "Tictactoe.h"

bool login();
bool registration();

int main() {
	int menu_choice, game_choice,tictactoe_mod_chocie;
	bool is_logged = false;

	std::cout << "~~~~~ MENU ~~~~~\n";
	std::cout << "Choose your action:\n1.Login\n2.Register\n3.EXIT" << std::endl;
	std::cin >> menu_choice;
	system("cls");
	if (menu_choice == 1) {
		while (is_logged == false) {
			is_logged = login();
		};
	}
	else if (menu_choice == 2) {
		while (!registration()) {};
		std::cout << "Good job, now you can login to your new account" << std::endl;
		is_logged = login();
	}
	else if (menu_choice == 3) {
		std::cout << "Goodbye, have a nice day!";
		return 0;
	}
		system("cls");
	if (is_logged == true) {
		std::cout << "Choose your game:\n1.Tic Tac Toe" << std::endl;
		std::cin >> game_choice;
		system("cls");
		if (game_choice == 1) {
			std::cout << "Welcome to Tic Tac Toe game! \nPlease select game mode" << std::endl;
			std::cout << "1. Player vs Player (local)" << std::endl;
			std::cout << "2. Player vs Player (online)" << std::endl;
			std::cin >> tictactoe_mod_chocie;
			system("cls");
			if (tictactoe_mod_chocie == 1) {
				std::cout << "Welcome, Player X start:";
				Tictactoe game1;
				game1.game();
			}
			else if (tictactoe_mod_chocie == 2) {
				WSADATA wsaData;
				if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
					std::cout << "Failed to initialize winsock" << std::endl;
					return 0;
				}

				SOCKET serverSocket, clientSocket;
				serverSocket = socket(AF_INET, SOCK_STREAM, 0);
				if (serverSocket == INVALID_SOCKET) {
					std::cout << "Failed to create socket" << std::endl;
					return 0;
				}

				sockaddr_in serverAddr, clientAddr;
				serverAddr.sin_family = AF_INET;
				serverAddr.sin_port = htons(12345);
				serverAddr.sin_addr.s_addr = INADDR_ANY;

				if (bind(serverSocket, (sockaddr*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) {
					std::cout << "Failed to bind socket" << std::endl;
					closesocket(serverSocket);
					WSACleanup();
					return 0;
				}

				if (listen(serverSocket, 1) == SOCKET_ERROR) {
					std::cout << "Failed to listen on socket" << std::endl;
					closesocket(serverSocket);
					WSACleanup();
					return 0;
				}

				std::cout << "Waiting for the opponent to connect..." << std::endl;

				int clientAddrSize = sizeof(clientAddr);
				clientSocket = accept(serverSocket, (sockaddr*)&clientAddr, &clientAddrSize);
				if (clientSocket == INVALID_SOCKET) {
					std::cout << "Failed to accept connection" << std::endl;
					closesocket(serverSocket);
					WSACleanup();
					return 0;
				}

				std::cout << "Opponent connected!" << std::endl;

				Tictactoe game;
				int position;
				char clientMessage[256];

				while (true) {
					std::cout << "Waiting for the opponent's move..." << std::endl;

					int opponentMove;
					if (recv(clientSocket, (char*)&opponentMove, sizeof(opponentMove), 0) == SOCKET_ERROR) {
						std::cout << "Failed to receive data from the client" << std::endl;
						closesocket(clientSocket);
						closesocket(serverSocket);
						WSACleanup();
						return 0;
					}

					if (!game.move(opponentMove, 'X')) {
						std::cout << "Invalid move received from the client. Ending the game." << std::endl;
						break;
					}

					game.showboard();

					std::cout << "Enter your move (1-9): ";
					std::cin >> position;

					if (position < 1 || position > 9) {
						std::cout << "Invalid move, try again!" << std::endl;
						continue;
					}
					if (!game.move(position, 'O'))
						continue;

					game.showboard();

					if (send(clientSocket, (char*)&position, sizeof(position), 0) == SOCKET_ERROR) {
						std::cout << "Failed to send data to the client" << std::endl;
						closesocket(clientSocket);
						closesocket(serverSocket);
						WSACleanup();
						return 0;
					}

					if (game.CheckResult())
						break;
				}
				closesocket(clientSocket);
				closesocket(serverSocket);
				WSACleanup();
				return 0;
			}
			}
			else
				std::cout << "Error";
			return 0;
		}
	}


bool login() {
	std::string username, password, u, p;
	std::fstream users;
	users.open("Users.txt", std::ios::in);
	int result = 0;
	std::cout << "~~~~~ LOGIN PANEL ~~~~~\n";
	std::cout << "Enter your username: ";
	std::cin >> username;
	std::cout << "Enter your password: ";
	std::cin >> password;

	while (users >> u >> p) {
		if (username == u && password == p) {
			result = 1;
		}
	}
	users.close();
	if (result == 1) {
		std::cout << "Login successful, hello " + username + "!\n";
		return true;
	}
	else {
		std::cout << "Login failed, try again\n";
		return false;
	}
}


bool registration() {
	std::string username, password;
	std::fstream users;

	std::cout << "~~~~~ REGISTRATION PANEL ~~~~~\n";
	std::cout << "Enter new username:";
	std::cin >> username;
	std::cout << "Enter your password: ";
	std::cin >> password;

	users.open("Users.txt", std::ios::in | std::ios::out | std::ios::app);
	users << std::endl << username << " " << password;
	users.close();
	system("cls");

	return true;
};
