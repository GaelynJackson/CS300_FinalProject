//CS 300 Project Two
//Gaelyn Jackson
//This will load course information from a file and display the infomration in a alphanumerica list and lets users search for individual courses

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <algorithm>

using namespace std;

//store course number, title, and prerequisites
struct Course {
	string courseNumber;
	string courseTitle;
	vector<string> prerequisites;

	//default constructors
	Course() {
		courseNumber = "";
		courseTitle = "";
	}
};

//bst where each node will have a course
struct Node {
	Course course;
	Node* left;
	Node* right;

	Node(Course aCourse) {
		course = aCourse;
		left = nullptr;
		right = nullptr;
	}
};

//class for bst
class BinarySearchTree {
	private:
	Node* root;

	//recursive function to insert course into bst
	void addNode(Node* node, Course course) {
		//insert on left side if smaller
		if (course.courseNumber < node->course.courseNumber) {
			if (node->left == nullptr) {
				node->left = new Node(course);
			}
			else {
				addNode(node->left, course);
			}
		}
		//insert on right side if larger
		else {
			if (node->right == nullptr) {
				node->right = new Node(course);
			}
			else {
				addNode(node->right, course);
			}
		}
	}

	//in-order traversal and show alphanumeric order
	void inOrder(Node* node) {
		if (node != nullptr) {
			inOrder(node->left);
			cout << node->course.courseNumber << ", " << node->course.courseTitle << endl;
			inOrder(node->right);
		}
	}

	//search courses
	Course search(Node* node, string courseNumber) {
		while (node != nullptr) {
			//course is found
			if (node->course.courseNumber == courseNumber) {
				return node->course;
			}
			//look left on tree
			if (courseNumber < node->course.courseNumber) {
				node = node->left;
			}
			//look right on tree
			else {
				node = node->right;
			}
		}
		//if not found, return empty course
		return Course();
	}
	public:
	//constructor
		BinarySearchTree() {
			root = nullptr;
	}
	//insert course
		void Insert(Course course) {
			if (root == nullptr) {
				root = new Node(course);
			}
			else {
				addNode(root, course);
			}
	}
	//print courses
		void PrintCourseList() {
			inOrder(root);
	}
	//search for course
		Course Search(string courseNumber) {
			return search(root, courseNumber);
	}
};

//read file and load course data into bst
void loadCourses(string fileName, BinarySearchTree& bst) {
	ifstream file(fileName);

	//if the file is opened successfully
	if (!file.is_open()) {
		cout << "Error: Unable to open file." << endl;
		return;
	}
	string line;
	//read file one line at a time
	while (getline(file, line)) {
		stringstream ss(line);

		Course course;
		string token;

		//first field
		getline(ss, course.courseNumber, ',');

		//second field
		getline(ss, course.courseTitle, ',');

		//prerequisites
		while (getline(ss, token, ',')) {
			course.prerequisites.push_back(token);
		}
		bst.Insert(course);
	}
	file.close();
	cout << "Courses loaded successfully." << endl;
}

//shows information for a specific course
void printCourseInfo(BinarySearchTree& bst) {
	string courseNumber;

	cout << "Enter course number: ";
	cin >> courseNumber;

	Course course = bst.Search(courseNumber);

	//course not found
	if (course.courseNumber.empty()) {
		cout << "Course not found." << endl;
		return;
	}

	cout << endl;

	cout << course.courseNumber << ", " << course.courseTitle << endl;

	cout << "Prerequisites: ";

	if (course.prerequisites.empty()) {
		cout << "None";
	}
	else {
		for (unsigned int i = 0;
			i < course.prerequisites.size();
			i++) {
			//look up prerequisite course
			Course prereq = bst.Search(course.prerequisites[i]);

			if (!prereq.courseNumber.empty()) {
				cout << prereq.courseNumber << " " << prereq.courseTitle;
			}
			else {
				cout << course.prerequisites[i];
			}

			if (i < course.prerequisites.size() - 1) {
				cout << ", ";
			}
		}
	}

	cout << endl;
}

//menu
int main() {

	BinarySearchTree bst;

	int choice = 0;
	string fileName;

	cout << "ABCU Advising Assistance Program." << endl;

	while (choice != 9) {
		cout << endl; 
		cout << "Menu:" << endl;
		cout << "1. Load Data Structure" << endl;
		cout << "2. Print Course List" << endl;
		cout << "3. Search Courses" << endl;
		cout << "9. Exit" << endl;
		cout << endl;

		cout << "Please enter a number: ";
		cin >> choice;

		switch (choice) {

			case 1:
				cout << "Enter file name: ";
				cin >> fileName;

				loadCourses(fileName, bst);
				break;

			case 2:
				cout << endl;
				cout << "Course List: " << endl;

				bst.PrintCourseList();
				break;

			case 3:
				printCourseInfo(bst);
				break;

			case 9:
				cout << endl;
				cout << "Goodbye!" << endl;
				break;

			default:
				cout << endl;
				cout << choice << " is not valid." << endl;
		}
	}

	return 0;
	//DEBUG only
	cout << "Trying to open file." << fileName << endl;
}


