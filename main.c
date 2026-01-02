#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <Windows.h>
void initialize(char a[][3], int row, int col);
int checkForWin(char a[][3], int row, int col);
void drawboard(char a[][3], int player, int mode, int row, int col);
int markBoard(char a[][3], int x, int player, int row, int col);



int main(void){

	char board[3][3];
	int flag = 0, player = 1, user_num, mark_board, mode = 1;

	initialize(board, 3, 3);

	while (1) {
		drawboard(board, player, 1, 3, 3);
		scanf("%d", &user_num);
		mark_board = markBoard(board, user_num, player, 3, 3);
		if (mark_board == 0 | mark_board == -1) {
			drawboard(board, player, 2, 3, 3);
		}
		else {
			flag = checkForWin(board, 3, 3);
			if (flag == 0) {
				// 무승부 아니면서 아직 우승자가 없을 때 -> 다음 player에게 넘기기
				if (player == 1) {
					player = 2;
				}
				else {
					player = 1;
				}
			}
			else if (flag == 1 | flag == 2) {
				// player가 우승했을 경우
				drawboard(board, player, 3, 3, 3);
				break;
			}
			else {
				// 무승부일 때
				drawboard(board, player, 4, 3, 3);
				break;
			}
		}	
	}

	return 0;
}

void initialize(char a[][3], int row, int col) {
	for (int i = 0; i < row; i++) {
		for (int j = 0; j < col; j++) {
			a[i][j] = ' ';
		}
	}
}

int checkForWin(char a[][3], int row, int col) {
	char first;
	int i = 0, j = 0, flag = 1;
	
	// 가로 줄 확인하기.
	for (i = 0; i < row; i++) {
		flag = 1;
		first = a[i][0];
		if (first != ' ') {
			// 사용자의 입력일 때만 확인.
			for (j = 1; j < col; j++) {
				if (first != a[i][j]) {
					flag = 0;
					break;
				}
			
			}
			if (flag == 1) {
				if (first == 'X') {
					return 1;
				}
				else {
					return 2;
				}
			}
		}

	}

	// 세로 줄 확인하기.
	for (i = 0; i < col; i++) {
		flag = 1;
		first = a[0][i];
		if (first != ' ') {
			for (j = 1; j < row; j++) {
				if (first != a[j][i]) {
					flag = 0;
					break;
				}
			}		
			if (flag == 1) {
				if (first == 'X') {
					return 1;
				}
				else {
					return 2;
				}
			}
		}
	}

	// 대각선 줄 확인하기(1)
	flag = 1;
	first = a[0][0];
	if (first != ' ') {
		for (i = 1; i < row; i++) {
			if (a[i][i] != first) {
				flag = 0;
				break;
			}
		}	
		if (flag == 1) {
			if (first == 'X') {
				return 1;
			}
			else {
				return 2;
			}
		}
	}
	


	// 대각선 줄 확인하기(2)
	flag = 1;
	first = a[row-1][0];
	if (first != ' ') {
		j = 1;
		for (i = row - 2; i >= 0; i--) {
			if (a[i][j] != first) {
				flag = 0;
				break;
			}
			j++;
		}	
		if (flag == 1) {
			if (first = 'X') {
				return 1;
			}
			else {
				return 2;
			}
		}
	}


	// 무승부 확인하기. (빙고 없는데 모든 칸이 찼을 때)
	flag = 1;
	for (i = 0; i < row; i++) {
		for (j = 0; j < col; j++) {
			if (a[i][j] == ' ') {
				flag = 0;
				break;
			}
		}
		if (flag == 0) {
			break;
		}
	}
	if (flag == 1) {
		return 3; // 무승부
	}

	return 0; // 무승부 아니면서 아직 우승자가 없을 때
}

void drawboard(char a[][3], int player, int mode, int row, int col) {
	system("cls");
	printf("Tic-Tac-Toe game\n\n");
	printf("player1 - X, player2 - O\n\n");
	COORD coord;
	coord.X = 0;
	coord.Y = 4;
	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
	int num = 1;
	printf("----- ----- -----\n");
	for (int i = 0; i < row; i++) {
		for (int j = 0; j < col; j++) {
			if (a[i][j] == ' ') {
				printf("  %d  |", num);
				num += 1;
			}
			else if (a[i][j] == 'X') {
				printf("  X  |");
				num += 1;
			}
			else {
				printf("  O  |");
				num += 1;
			}
		}
		printf("\n----- ----- -----\n");
	}
	
	if (mode == 1 | mode == 2) {
		printf("Player %d, enter a number: ", player);
		if (mode == 2) {
			printf("\nInvalid move.");
			Sleep(400);
		}
	}
	else if (mode == 3) {
		printf("=> Player %d win!", player);
	}
	else {
		printf("There's no winner.");
	}

	
}

int markBoard(char a[][3], int x, int player, int row, int col) {
	if (x >= 1 && x < 4) {
		if (a[0][x - 1] == ' ') {
			if (player == 1) {
				a[0][x - 1] = 'X';
			}
			else {
				a[0][x - 1] = 'O';
			}
		}
		else {
			// 이미 player에게 선택된 칸
			return 0;
		}
	}
	else if (x >= 4 && x < 7) {
		if (a[1][x - 4] == ' ') {
			if (player == 1) {
				a[1][x - 4] = 'X';
			}
			else {
				a[1][x - 4] = 'O';
			}
		}
		else {
			// 이미 player에게 선택된 칸
			return 0;
		}
	}
	else if (x >= 7 && x <= 9) {
		if (a[2][x - 7] == ' ') {
			if (player == 1) {
				a[2][x - 7] = 'X';
			}
			else {
				a[2][x - 7] = 'O';
			}
		}
		else {
			// 이미 player에게 선택된 칸
			return 0;
		}
	}
	else {
		// 유효하지 않은 번호(1 ~ 9 밖의 범위)를 입력한 경우
		return -1;
	}
	return 1; // 정상적으로 입력한 경우
}
