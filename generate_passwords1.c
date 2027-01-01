#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <ncurses.h>

int main() {
	initscr();
	noecho();
	keypad(stdscr, TRUE);
	curs_set(0);
	
	const char *words[] = { "                        HI", 
				"U CAN USE THIS PROGRAM TO GENERATE YOUR UNIQUE PASSWORD", 
				"           PLEASE PRESS 'S' TO START"};
	for (int y = 0; y < 3; y++){ 
		mvprintw(LINES / 2 + y, COLS / 2 - 24, "%s", words[y]);
	}
	refresh();
	
	int ch = getch();
	int h = 0;

	do {	
		if (ch == 'S' || ch == 's') {
			clear();
			if (h == 0) attron(A_REVERSE);
			mvprintw(LINES / 2, COLS / 2 - 12, "generate a random passw");
			attroff(A_REVERSE);
			
			if (h == 1) attron(A_REVERSE);
			mvprintw(LINES / 2 + 1, COLS / 2 - 20, "generate a passw with your personal data");
			attroff(A_REVERSE);
			refresh();
		}
		
		ch = getch();
		if (ch == KEY_UP) { h = 0; ch = 's'; };
		if (ch == KEY_DOWN) { h = 1; ch = 's'; };

		if (ch == '\n') {
			//random passw
			if (h == 0) {
				clear();
				mvprintw(LINES / 2 + 1, COLS / 2 - 20, "random");
				refresh();
			}
			//own users passw
			if (h == 1) {
				int ch1;
				int h1 = 0;

				clear();
				char text[100];
				attron(A_BOLD);
				mvprintw(LINES / 2 + 3, COLS / 2 - 66, "if that's all tap ENTER");
				mvprintw(LINES / 2 + 2, COLS / 2 - 66, "(write words separated by spaces)");
				mvprintw(LINES / 2 + 1, COLS / 2 - 66, "please enter information what you want to use in passw: ");
				attroff(A_BOLD);
				refresh();

				echo();
				curs_set(1);
				getnstr(text, 99);
				noecho();
				curs_set(0);
				
				do {
					clear();
					mvprintw(LINES / 2 + 1, COLS / 2 - 66, "are you sure?");

					if (h1 == 0) attron(A_REVERSE);
					mvprintw(LINES / 2 + 1, COLS / 2 - 48, "|YES|");
					attroff(A_REVERSE);
					if (h1 == 1) attron(A_REVERSE);
					mvprintw(LINES / 2 + 1, COLS / 2 - 40, "|NO I WANT TO CORRECT|");
					attroff(A_REVERSE);

					refresh();
					ch1 = getch();

					if (ch1 == KEY_LEFT) { h1 = 0; }
					if (ch1 == KEY_RIGHT) { h1 = 1; }
				} while (ch1 != KEY_ENTER);

			}
			
		}

	} while (ch != 'Q' && ch != 'q');
	
	if (ch == 'Q' || ch == 'q') {
                endwin();
                return 0;
        }
	endwin();
	return 0;
}
