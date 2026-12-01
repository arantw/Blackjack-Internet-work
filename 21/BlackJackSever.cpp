#define _CRT_SECURE_NO_WARNINGS
#include<iostream>
#include<cstdlib>
#include<winsock.h>
#include <stdlib.h>
#include <stdio.h>
#include<string.h>
#include <stdarg.h>
#include <time.h>
#pragma comment(lib,"wsock32.lib")

int card();
int Check(int b);
int CheckAce(int b);
int closeSever();
int printfclient(const char* format, ...);
SOCKET hClient;
SOCKET hSock;
int Ace = 0;
int newCard;

int main() {

	//連線端
	WSADATA wsaData = { 0 };
	WORD wVer = MAKEWORD(2, 2);
	WSAStartup(wVer, &wsaData);

	hSock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

	sockaddr_in saListen;
	saListen.sin_family = AF_INET;
	saListen.sin_port = htons(10000);
	saListen.sin_addr.s_addr = htonl(INADDR_ANY);
	bind(hSock, (sockaddr*)&saListen, sizeof(sockaddr));

	listen(hSock, 5);
	printf("waiting for connection ... \n");

	sockaddr_in saClient;
	int nSALen = sizeof(sockaddr);
	hClient = accept(hSock, (sockaddr*)&saClient, &nSALen);
	/*
	int m, n;
	char buffer[100];
	printf("waiting for data ... \n");
	m = recv(hClient, buffer, sizeof(buffer), 0);
	printf("\t %d bytes received\n\t dumping received data:\n", m);
	for (n = 0; n < m; n++)
		printf("\t\t #%2d \t %2x \t %c\n", n, buffer[n], buffer[n]);
	printf("send back to client\n\t %d bytes sent\n", send(hClient, buffer, sizeof(buffer), 0));
	*/

	//21點
	srand((unsigned)time(NULL));
	int playerCard = 0;
	char buffer[100];
	int client;
	do {
		printfclient("Enter 1 to start the game: \n");
		client = recv(hClient, buffer, sizeof(buffer)-1, 0);
		if (client == 0|| client == -1)
			break;
		buffer[client] = '\0';
		int player = atoi(buffer);
		if (player == 1) {
			printf("Starting game...\n");
			printfclient("Starting game...\n");
			newCard = card();
			playerCard+= newCard;
			newCard = card();
			playerCard+= newCard;
			if(playerCard>21)
				playerCard =CheckAce(playerCard);
		}else
			printfclient("Invalid input\n");
	} while (playerCard <= 0);
	if (client == 0) {
		printf("Client disconnected.\n");
		closeSever();
		return 0;
	}

	if (playerCard<21) {
		int player;
		int Counter = 0;
		do {
			printfclient("%d\n", playerCard);
			printfclient("Double: 1/Hit: 2/Stand: 3\n");
			client = recv(hClient, buffer, sizeof(buffer)-1, 0);
			if(client == -1) {
				closeSever();
				return 0;
			}
			buffer[client] = '\0';
			player = atoi(buffer);
			if (player == 1&& Counter==0) {
				printfclient("Double\n");
				playerCard += card();
				playerCard = CheckAce(playerCard);
				Counter++;
				break;
			}
			else if(player==1&&Counter!=0) {
				printfclient("You have already doubled your bet.\n");
			}
			if (player == 2) {
				printfclient("Hit\n");
				playerCard += card();
				playerCard = CheckAce(playerCard);
				Counter++;
			}
			if (player == 3) {
				printfclient("Stand\n");
				break;
			}
		} while (Check(playerCard) == 1);
	}
	else if (playerCard == 21) {
		printfclient("21! BlackJack!\n");
		closeSever();
		return 0;
	}else{
		printfclient("Bust! You lose!\n");
		closeSever();
		return 0;
	}
	printfclient("%d\n", playerCard);
	if (playerCard <= 21){
		printfclient("Dealer round\n");
		Ace = 0;
		int DealerCard = 0;
		while (DealerCard < 17 && DealerCard <= playerCard) {
			int newCard = card();
			DealerCard += newCard;
			DealerCard = CheckAce(DealerCard);
		}
		printfclient("%d\n", DealerCard);
		if (DealerCard > 21)
			printfclient("Dealer busts!\n");
		if (DealerCard <= 21 && DealerCard > playerCard)
			printfclient("Dealer wins!\n");
		if (DealerCard == playerCard) 
			printfclient("Push! It's a tie!\n");
		if(DealerCard<playerCard) 
			printfclient("You win!\n");
		
	}else
		printfclient("You lose!\n");
	closeSever();
	return 0;

}

int printfclient(const char* format, ...) {
	char buffer[1024];
	va_list args;
	va_start(args, format);
	int result = vsnprintf(buffer, sizeof(buffer), format, args);
	va_end(args);
	send(hClient, buffer, strlen(buffer), 0);
	return result;
}

int closeSever() {
	closesocket(hSock);
	closesocket(hClient);
	WSACleanup();
	system("PAUSE");
	return EXIT_SUCCESS;
}

int card(){
	int a = rand() % 13 + 1;
	if(a>=10)
		a = 10;
	if (a == 1) {
		a = 11;
		Ace++;
	}
	printfclient("%d\n", a);
	return a;
}

int Check(int b) {
	if (b < 21) {
		return 1;
	}
	else if (b == 21) {
		return 0;
	}
	else {
		return 3;
	}
}
int CheckAce(int b) {
	if (b > 21 && Ace > 0) {
		b -= 10;
		Ace--;
		return b;
	}
	else
		return b;
}