#include <iostream>

using namespace std;


class Rectangle{

private: 
	float length;
	float width;
public:
	void setLength(float len){
		if(len >=0)
			length = len;
		else
			cout <<"Error , please enter a valid value";
	}

	float getLength(){
		return length;
	}

};

int main(){

	Rectangle myRect;
	myRect.setLength(10.0);
	cout << myRect.getLength()<<"\n";
	myRect.setLength(13);
	cout <<myRect.getLength()<<"\n";
	return 0;
}