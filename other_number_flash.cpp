//A different version of Number Flash from Flash Focus. Instead of entering each number one by one,
//you can enter the entire string of numbers in one shot.

//Use this software however you like. Credit is appreciated, but not required.
#include <iostream>
#include <ctime>
#include <cstdlib>
#include <string>
#include <vector>
#include <thread>
#include <chrono>
#include <limits>

bool ifFull() {return !std::cin.eof() && std::cin.peek() != '\n';}
void clearAll() {std::cin.clear(); std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');}
void sleep() {std::this_thread::sleep_for(std::chrono::milliseconds(190));}
void delay() {std::this_thread::sleep_for(std::chrono::seconds(1));}

void create_stack(std::string& vec, const int b) {
vec.clear();
for (int i = 0; i < b; i++)
vec.push_back((std::rand()%10)+48);

}

std::ostream& operator<< (std::ostream& out, std::vector<int>& vec) {
for (int a : vec) out << a;
return out;
}

bool passLevel(int& count, int correct) {
return count == correct;
}

void countDown() {
int a = 3;
do {
std::cout << a--; std::cout.flush();
delay();
for (int i = 0; i < 100; i++) std::cout << '\n';
} while (a > 0);

}

int main() {
std::srand(std::time({}));
int level{};
while (1) {
std::cout << "Enter the level to train at: ";
std::cin >> level;
if (ifFull()) {std::cout << "Enter an integer\n"; clearAll();}
else break;
}

const int problem_count = 3;
std::string queue {};
std::string player_answer{};
int problem_correct{};
int number_correct{};

std::cout << "Enter the numbers as they appear on screen from left to right\n";
std::this_thread::sleep_for(std::chrono::seconds(3));

for (int i = 0; i < 15; i++) {

for (int i = 0; i < problem_count; i++) {
countDown();
create_stack(queue, level);
std::cout << queue; 
std::cout.flush(); 
sleep();
for (int i = 0; i < 100; i++) std::cout << '\n';


std::cout << "Enter the numbers in order" << std::endl;
std::cin >> player_answer;


if (player_answer == queue) {std::cout << "You got it right" << std::endl;
++problem_correct;
delay();
for (auto a : player_answer) std::cout << a; std::cout << std::endl;
delay();
}

else {std::cout << "You got it wrong" << std::endl;
delay();
for (auto a : player_answer) std::cout << a; std::cout << std::endl;
delay();
for (auto a : queue) std::cout << a; std::cout << std::endl;
delay();
}
number_correct = 0;
player_answer.clear();
}

if (problem_correct == problem_count) {std::cout << "You go up a level\n"; ++level; }
else if (problem_correct == 0) {std::cout << "You go down a level\n"; --level; }
else std::cout << "You stay at the same level\n";
problem_correct = 0;
delay();
delay();
}

std::cout << "Thanks for playing\n";
return 0;

}
