#include<iostream>
#include<sstream>
#include<fstream>
#include<string>
using namespace std;

void robotparser(ifstream &file,int num);
void locparser(ifstream &file,int num);
void connectionparser(ifstream &file,int num);
void Paramparser(stringstream &line);
void requestparser(ifstream &file, int num);
void eventparser(ifstream &file, int num);