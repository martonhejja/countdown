// Main function
#include <stdio.h>
#include <time.h>
#include <errno.h>
#include <Windows.h>
#include <synchapi.h>

#define MINUTE 60
#define HOUR (60 * MINUTE)
#define DAY (24 * HOUR)
#define MONTH (28 * DAY)
#define YEAR (13 * MONTH + 1 * DAY)

int main() {
	HANDLE c = GetStdHandle(STD_OUTPUT_HANDLE);
	const COORD co = { 0, 0 };
	// Disable cursor
	CONSOLE_CURSOR_INFO cci;
	GetConsoleCursorInfo(c, &cci);
	cci.bVisible = FALSE;
	SetConsoleCursorInfo(c, &cci);

	FILE* f = fopen("countdown.txt", "r");
	if (f == NULL) {
		fprintf(stderr, "Error (please create countdown.txt): %s", strerror(errno));
		return EXIT_FAILURE;
	}

	// Read buffer
	char buf[BUFSIZ] = { 0 };
	while (TRUE) {
		time_t now = time(NULL);

		// Read data lines (title, date, message)
		while (!feof(f)) {
			// Title
			if (fgets(buf, BUFSIZ, f) == NULL) break;
			printf("%s", buf);

			// Date
			if (fgets(buf, BUFSIZ, f) == NULL) break;
			printf("%s", buf);
			struct tm event = { 0 };
			if (sscanf(buf, "%d-%d-%d %d:%d ", &event.tm_year, &event.tm_mon, &event.tm_mday, &event.tm_hour, &event.tm_min) < 5) break;
			event.tm_isdst = -1;
			event.tm_year -= 1900;
			event.tm_mon--;
			time_t then = mktime(&event);
			time_t diff = then - now;
			time_t diff2 = diff; // Bugfix: pre-save diff
			int years = diff / YEAR;
			diff -= (size_t)years * YEAR;
			int months = diff / MONTH; // Lunar months
			diff -= (size_t)months * MONTH;
			int days = diff / DAY;
			diff -= (size_t)days * DAY;
			int hours = diff / HOUR;
			diff -= (size_t)hours * HOUR;
			int minutes = diff / MINUTE;
			diff -= (size_t)minutes * MINUTE;

			// Message, if necessary
			if (fgets(buf, BUFSIZ, f) == NULL) break;
			if (diff2 > 0) // Output diff // Bugfix: use diff2, otherwise seconds=0 would not trigger this
				printf("%d year(s), %d month(s), %d days(s), %02d:%02d:%02lld\n\n", years, months, days, hours, minutes, diff);
			else { // Print message
				// Correct message string
				buf[strlen(buf) - 1] = '\0';
				printf("%s (%d year(s), %d month(s), %d day(s) ago)\n\n", buf, -years, -months, -days);
			}
		}

		Sleep(1000);
		rewind(f);

		// Clear console - redraw used instead
		//CONSOLE_SCREEN_BUFFER_INFO csbi;
		//GetConsoleScreenBufferInfo(c, &csbi);
		//int read_ = 0;
		//FillConsoleOutputCharacter(c, TEXT(' '), csbi.dwSize.X * csbi.dwSize.Y, co, &read_);
		SetConsoleCursorPosition(c, co);
	}

	fclose(f);
	return EXIT_SUCCESS;
}