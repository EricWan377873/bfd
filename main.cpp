#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <conio.h>
#include <cmath>
using namespace std;
void exit_by_invalid_parameter(int argc, char* argv[]) {
	cout << "Usage: " << argv[0] << " [-d] [-m=SIZE] [-t=TYPE] program.bf [input.txt]" << endl;
	cout << "  -d: Debug mode" << endl;
	cout << "  -m=SIZE: Memory size (default: 30000)" << endl;
	cout << "  -t=TYPE: Data type: 0=int8, 1=int16, 2=int32 (default: 0)" << endl;
	cout << "  -h: Show help." << endl;
	exit(1);
}
void help(char *name) {
	cout << "Run mode: read code from file and input from file, output to console." << endl;
	cout << "Debug mod: print debug information. Include the memory, code, and input." << endl;
	cout << "Under debug mode:" << endl;
	cout << "use \"[R]un to end\" to run the program and don't stop;" << endl;
	cout << "use \"[N]ext step\" to step to next step;" << endl;
	cout << "use \"next [B]reakpoint\" to goto next breakpoint." << endl;
	cout << "use \"[S]top\" to exit." << endl;
	cout << "Input the operations to the stdin." << endl;
	cout << "To avoid unexpected bugs, please don't move cursor of the console until the program is stopped." << endl;
	cout << endl;
	cout << "Usage: " << name << " [-d] [-m=SIZE] [-t=TYPE] program.bf [input.txt]" << endl;
	cout << "  -d: Debug mode" << endl;
	cout << "  -m=SIZE: Memory size (default: 30000)" << endl;
	cout << "  -t=TYPE: Data type: 0=int8, 1=int16, 2=int32 (default: 0)" << endl;
	cout << "  -h: Show help." << endl;
}
bool debug_mode;
int m = 30000, t, n;
int code_cursor, input_cursor, pointer;
string code, input_string, output_string;
vector<int> left_match, right_match;
vector<unsigned long long> memory;
unsigned long long max_value[3]{255ull, 4294967295ull, 18446744073709551615ull};
vector<int> updated_memory;
void run() {
	switch (code[code_cursor]) {
		case '[' :
			if (!memory[pointer]) {
				code_cursor = right_match[code_cursor];
			}
			break;
		case ']' :
			if (memory[pointer]) {
				code_cursor = left_match[code_cursor];
			}
			break;
		case '+' :
			memory[pointer] = (memory[pointer] + 1) & max_value[t];
			break;
		case '-' :
			updated_memory.push_back(pointer);
			memory[pointer] = (memory[pointer] - 1) & max_value[t];
			break;
		case '>' :
			pointer = (pointer + 1) % m;
			break;
		case '<' :
			pointer = (pointer + m - 1) % m;
			break;
		case ',' :
			if (input_cursor == (int)input_string.size()) {
				memory[pointer] = max_value[t];
			} else {
				memory[pointer] = input_string[input_cursor++];
			}
			break;
		case '.' :
			output_string.push_back(memory[pointer]);
	}
	code_cursor++;
}
void run_to_end() {
	while (code_cursor != n) {
		run();
	}
}
#define BEGIN_RED "\033[1;31m"
#define END_RED "\033[0m"
int printed_code_cursor, printed_input_cursor, tot_printed_lines;
int memory_width[3]{8, 8, 4};
int m_width, v_width;
int int_width(int x) {
	if (!x) return 1;
	return int(log10(x)) + 1;
}
string fixed_width_int(int x, int width) {
	string s = to_string(x);
	if ((int)s.size() < width) {
		s = string(width - s.size(), ' ') + s;
	}
	return s;
}
void print() {
	printed_code_cursor = code_cursor;
	printed_input_cursor = input_cursor;
	tot_printed_lines = 0;
	m_width = int_width(m);
	v_width = int_width(max_value[t]);
	cout << endl;
	tot_printed_lines++;
	cout << "code:" << endl;
	tot_printed_lines++;
	if (!code.empty()) {
		for (int i = 0; i < n; i++) {
			if (i == code_cursor) {
				cout << BEGIN_RED;
			}
			cout << code[i];
			if (i == code_cursor) {
				cout << END_RED;
			}
			if (i == n - 1 || !(i & 63)) {
				cout << endl;
				tot_printed_lines++;
			}
		}
	}
	cout << "---" << endl;
	tot_printed_lines++;
	cout << "input:" << endl;
	tot_printed_lines++;
	if (!input_string.empty()) {
		for (int i = 0; i < (int)input_string.size(); i++) {
			if (i == input_cursor) {
				cout << BEGIN_RED;
			}
			cout << input_string[i];
			if (i == input_cursor) {
				cout << END_RED;
			}
			if (i == (int)input_string.size() - 1 || (i & 63) == 63) {
				cout << endl;
				tot_printed_lines++;
			}
		}
	}
	cout << "---" << endl;
	tot_printed_lines++;
	cout << "output:" << endl;
	tot_printed_lines++;
	if (!output_string.empty()) {
		for (int i = 0; i < (int)output_string.size(); i++) {
			cout << output_string[i];
			if (i == (int)output_string.size() - 1 || (i & 63) == 63) {
				cout << endl;
				tot_printed_lines++;
			}
		}
	}
	cout << "---" << endl;
	tot_printed_lines++;
	cout << "memory:" << endl;
	tot_printed_lines++;
	for (int i = 0; i < m; i += memory_width[t]) {
		int r = min(m - 1, i + memory_width[t] - 1);
		cout << '[' << fixed_width_int(i, m_width) << " : " << fixed_width_int(r, m_width) << "] ";
		for (int j = i; j <= r; j++) {
			if (j == 0) {
				cout << BEGIN_RED;
			}
			cout << fixed_width_int(memory[j], v_width);
			if (j == 0) {
				cout << END_RED;
			}
			if (j != r) {
				cout << ',';
			}
		}
		cout << endl;
		tot_printed_lines++;
	}
}
void reprint() {
	cout << "\033[" << tot_printed_lines + 1 << "T";
	print();
}
int main(int argc, char* argv[]) {
	for (int i = 1; i < argc; i++) {
		if (argv[i][0] == '-' && argv[i][1] == 'h' && argv[i][2] == '\0') {
			help(argv[0]);
			return 0;
		}
	}
	int code_file = -1, input_file = -1;
	for (int i = 1; i < argc; i++) {
		if (argv[i][0] != '-') {
			if (!~code_file) {
				code_file = i;
			} else if (!~input_file) {
				input_file = i;
			} else {
				exit_by_invalid_parameter(argc, argv);
			}
		} else {
			if (argv[i][1] == 'd' && argv[i][2] == '\0') {
				debug_mode = true;
			} else if (argv[i][1] == 'm' && argv[i][2] == '=') {
				m = 0;
				char *p = argv[i] + 3;
				while (*p) {
					if (*p < '0' || *p > '9') {
						cout << "m must be an unsigned integer" << endl;
						exit_by_invalid_parameter(argc, argv);
					}
					m = (m << 3) + (m << 1) + (*(p++) ^ '0');
				}
				if (!m) {
					cout << "m must be an positive integer" << endl;
					exit_by_invalid_parameter(argc, argv);
				}
			} else if (argv[i][1] == 't' && argv[i][2] == '=') {
				switch (argv[i][3]) {
					case '0' :
						t = 0;
						break;
					case '1' :
						t = 1;
						break;
					case '2' :
						t = 2;
						break;
					default :
						cout << "t must be an unsigned integer in {0, 1, 2}" << endl;
						exit_by_invalid_parameter(argc, argv);
				}
				if (argv[i][4] != '\0') {
					cout << "t must be an unsigned integer in {0, 1, 2}" << endl;
					exit_by_invalid_parameter(argc, argv);
				}
			} else {
				exit_by_invalid_parameter(argc, argv);
			}
		}
	}
	if (!~code_file) {
		exit_by_invalid_parameter(argc, argv);
	}
	ifstream code_ifs(argv[code_file]);
	if (~input_file) {
		ifstream input_ifs(argv[input_file]);
		stringstream input_ss;
		input_ss << input_ifs.rdbuf();
		input_string = input_ss.str();
	}
	vector<int> loop_stack;
	for (int i = 0; true; i++) {
		char c = code_ifs.get();
		if (c == EOF) {
			break;
		}
		left_match.push_back(0);
		right_match.push_back(0);
		switch (c) {
			case '[' :
				loop_stack.push_back(i);
				code.push_back(c);
				break;
			case ']' :
				if (loop_stack.empty()) {
					cout << "incorrect bracket matching" << endl;
					return 2;
				}
				code.push_back(c);
				left_match.back() = loop_stack.back();
				right_match[loop_stack.back()] = i;
				loop_stack.pop_back(); 
				break;
			case '+' :
			case '-' :
			case '<' :
			case '>' :
			case ',' :
			case '.' :
				code.push_back(c);
				break;
			default :
				if (c == '|' && debug_mode) {
					code.push_back(c);
				} else {
					left_match.pop_back();
					right_match.pop_back();
					i--;
				}
		}
	}
	if (!loop_stack.empty()) {
		cout << "incorrect bracket matching" << endl;
		return 2;
	}
	n = code.size();
	memory.resize(m);
	if (!debug_mode) {
		run_to_end();
		cout << output_string << endl;
		return 0;
	}
	print();
	while (true) {
		if (code_cursor >= n) {
			return 0;
		}
		string s;
		getline(cin, s);
		for (char c : s) {
			switch (c) {
				case 'R' :
				case 'r' :
					run_to_end();
					reprint();
					break;
				case 'N' :
				case 'n' :
					run();
					reprint();
					break;
				case 'B' :
				case 'b' :
					while (code_cursor != n && code[code_cursor] != '|') {
						run();
					}
					reprint();
					code_cursor++;
					break;
				case 'S' :
				case 's' :
					return 0;
			}
		}
	}
	return 0;
}