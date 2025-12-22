// ProjectTwo.cpp : This file contains the 'main' function. Program execution begins and ends there.
// //============================================================================
// Name        : ProjectTwo.cpp
// Author      : Stephanie Soto
// Description : Project Two
//============================================================================
//

#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <fstream>
#include <map>
#include <limits>
#include <algorithm>

using namespace std;

// Course object
struct Course {

	string courseNumber;
	string courseName;
	vector<string> prerequisites;

};
// Tree node structure
struct Node {
	Course course;
	Node* left;
	Node* right;

	// Default constructor
	Node() {
		left = nullptr;
		right = nullptr;
	}

	// Constructor initializes with a course
	Node(Course aCourse) : Node() {
		course = aCourse;
	}
};

// Binary Search Tree class definition
class BinarySearchTree {

// Private methods
private:

	// Root of the BST
	Node* root;
	void addNode(Node* node, Course course);
	void inOrder(Node* node);

// Public methods
public:
	BinarySearchTree();
	void InOrder();
	void Insert(Course course);
	Course Search(string courseNumber);

};

// Default constructor
BinarySearchTree::BinarySearchTree() {

	// Root = nullptr
	root = nullptr;
}

// Public in-order traversal calling private functions
void BinarySearchTree::InOrder() {
	inOrder(root);
}

// Insert a course into the BST
void BinarySearchTree::Insert(Course course) {

	if (root == nullptr) {

		// If tree is empty, create root node
		root = new Node(course);
	}

	else {

		// Otherwise, recursively add to correct position
		this->addNode(root, course);
	}
}

// Search for a course by course number
Course BinarySearchTree::Search(string courseNumber) {

	// Empty course object
	Course course;
	Node* curr = root;

	// Traverse tree unitl course is found or node is null
	while (curr != nullptr)	{

		// Found course number that matches
		if (curr->course.courseNumber == courseNumber) {
			return curr->course;
		}

		// Search left subtree
		else if (courseNumber < curr->course.courseNumber) {
			curr = curr->left;
		}

		// Search right subtree
		else {
			curr = curr->right;
		}

	}

	// Return empty course if not found
	return course;
}

// Adding a node to BST in an alphanumeric form
void BinarySearchTree::addNode(Node* node, Course aCourse) {

	// If new course number is smaller, go left
	if (node->course.courseNumber.compare(aCourse.courseNumber) > 0) {
		if (node->left == nullptr) {
			node->left = new Node(aCourse);
		}

		else {
			this->addNode(node->left, aCourse);
		}
	}

	// If new course number is larger/equal, go right
	else {
		if (node->right == nullptr) {
			node->right = new Node(aCourse);
		}
		else {
			this->addNode(node->right, aCourse);
		}
	}
}

// Print sorted courses through recursive in-order traversal
void BinarySearchTree::inOrder(Node* node) {

	// If node != nullptr
	if (node != nullptr) {

		// Visit left subtree
		inOrder(node->left);

		// Display course info
		cout << node->course.courseNumber << ", " << node->course.courseName << endl;

		// Visit right subtree
		inOrder(node->right);
		
	}
	return;
}

// Function to load courses from CSV file
void loadCourses(string filename, BinarySearchTree* bst) {

	// Open CSV file
	ifstream file(filename);

	// If file cannot open with error message
	if (!file.is_open()) {
		cout << "Error: Could not open file " << filename << endl;
		return;
	}

	string line;

	// Read each line from file
	while (getline(file, line)) {
		stringstream ss(line);
		string courseNumber, courseName, prereq;
		vector<string> prereqs;

		// Read course number
		getline(ss, courseNumber, ',');
		// Read course name
		getline(ss, courseName, ',');
		// Read prerequisites (may be multiple, separated by commas)
		while (getline(ss, prereq, ',')) {
			if (!prereq.empty()) {
				prereqs.push_back(prereq);
			}
		}

		// Create course object
		Course course;
		course.courseNumber = courseNumber;
		course.courseName = courseName;
		course.prerequisites = prereqs;

		// Insert into BST
		bst->Insert(course);
	}

	// Close file
	file.close();

	// Message when file loaded successfully
	cout << "Courses loaded successfully!" << endl;
}


int main() {

	// Create BST
	BinarySearchTree* bst = new BinarySearchTree();

	// User input for course search
	string courseNum;

	// Menu choice; set choice = 0
    int choice = 0;

	cout << "Welcome to the course planner." << endl;

	// Menu loop until user chooses 9
	while (choice != 9) {
		cout << endl;
		cout << "  1. Load Data Structure." << endl;
		cout << "  2. Print Course List." << endl;
		cout << "  3. Print Course." << endl;
		cout << "  9. Exit" << endl << endl;

		// Asking user's input for choice
		cout << "Enter you choice: ";

		// User's input
		cin >> choice;

		// Input validation for non-numeric input
		if (cin.fail()) {
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << "Invalid input. Please enter a number." << endl << endl;
			continue;
		}

		// Menu selections
		switch (choice) {

			
		// Load data from file
		case 1: 
			loadCourses("CS 300 ABCU_Advising_Program_Input.csv", bst);
			break;
		
		// Print sorted course information
		case 2:
			cout << "Here is a sample schedule:" << endl << endl;
			bst->InOrder();
			break;

		// Search for a specific course to display
		case 3:
			cout << "What course do you want to know about?";
			cin >> courseNum;

			// Normalize input of uppercase and lowercase to search for course
			transform(courseNum.begin(), courseNum.end(), courseNum.begin(), ::toupper);

			// Search for the course
			{
				Course course = bst->Search(courseNum);

				// If courseNumber is empty, it means not found
				if (course.courseNumber.empty()) {
					cout << "Course: " << courseNum << " not found." << endl;
				}
				else {
					cout << course.courseNumber << ", " << course.courseName << endl;

					if (!course.prerequisites.empty()) {
						cout << "Prerequisites: ";
						for (int i = 0; i < course.prerequisites.size(); ++i) {

							// Look up each prerequisite in the BST
							Course prereqCourse = bst->Search(course.prerequisites[i]);
							if (!prereqCourse.courseNumber.empty()) {
								cout << prereqCourse.courseNumber << " (" << prereqCourse.courseName << ")";
							}

							// Fallback if prerequisite not found in BST
							else {
								cout << course.prerequisites[i];
							}
							if (i < course.prerequisites.size() - 1) {
								cout << ", ";
							}
						}
						cout << endl;
					}

					// Course does not have prerequisites
					else {
						cout << "Prerequisites: None" << endl;
					}
				}
			}
			break;

		// Invalid number input 
		default:
			cout << choice << " is not valid option." << endl;
		}
	}

	// Exit message when choice = 9
	cout << "Thank you for using the course planner!" << endl;

	return 0;
}

