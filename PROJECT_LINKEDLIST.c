#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct student {
	int id;
	char name[50];
	int age;
	float gpa;
};

struct node {
	struct student data;
	struct node *next;
};

struct node *head = NULL;

// ===== Function Prototypes =====
void addStudent(void);
void displayStudents(void);
void searchStudentByID(int id);
void updateStudent(int id);
float calculateAverageGPA(void);
void searchHighestGPA(void);
void deleteStudent(int id);

// ===== Main Function =====
int main(void) {
	setvbuf(stdout, NULL, _IONBF, 0);
	setvbuf(stderr, NULL, _IONBF, 0);

	int choice, id;
	while (1) {
		printf("\n===== Student Management System =====\n");
		printf("1. Add a student\n");
		printf("2. Display students\n");
		printf("3. Search student by ID\n");
		printf("4. Update student info\n");
		printf("5. Delete student\n");
		printf("6. Average GPA\n");
		printf("7. Search for student with highest GPA\n");
		printf("8. Exit\n");
		printf("Enter choice: ");
		if (scanf("%d", &choice) != 1) {
			printf("Invalid input!\n");
			break;
		}

		switch (choice) {
		case 1:
			addStudent();
			break;
		case 2:
			displayStudents();
			break;
		case 3:
			printf("Enter student ID: ");
			scanf("%d", &id);
			searchStudentByID(id);
			break;
		case 4:
			printf("Enter student ID to update: ");
			scanf("%d", &id);
			updateStudent(id);
			break;
		case 5:
			printf("Enter student ID to delete: ");
			scanf("%d", &id);
			deleteStudent(id);
			break;
		case 6:
			printf("Average GPA: %f\n", calculateAverageGPA());
			break;
		case 7:
			searchHighestGPA();
			break;
		case 8:
			printf("Exiting program...\n");
			return 0;
		default:
			printf("Invalid choice! Please try again.\n");
		}
	}
	return 0;
}

// ===== Function Definitions =====
void addStudent(void) {
	int id, age;
	char name[50];
	float gpa;
	struct node *current = head;

	printf("Please enter the ID: ");
	if (scanf("%d", &id) != 1) {
		printf("Invalid input!\n"); return;
	}

	while (current != NULL) {
		if (id == current->data.id) {
			printf("ID already taken.\n");
			return;
		}
		current = current->next;
	}

	struct node *link = (struct node*) malloc(sizeof(struct node));
	if (link == NULL) {
		printf("No memory available.\n");
		return;
	}

	printf("Please enter the name: ");
	scanf(" %[^\n]", name);
	printf("Please enter the age: ");
	if (scanf("%d", &age) != 1) {
		printf("Invalid input!\n");
		return;
	}
	printf("Please enter the GPA: ");
	if (scanf("%f", &gpa) != 1) {
		printf("Invalid input!\n");
		 return;
	}

	link->data.id = id;
	strncpy(link->data.name, name, sizeof(link->data.name) - 1);
	link->data.name[sizeof(link->data.name) - 1] = '\0';
	link->data.age = age;
	link->data.gpa = gpa;
	link->next = NULL;

	if (head == NULL) {
		head = link;
	} else {
		current = head;
		while (current->next != NULL) {
			current = current->next;
		}
		current->next = link;
	}

	printf("Student added successfully.\n");
}

void displayStudents(void) {
	if (head == NULL) {
		printf("No students to display.\n");
		return;
	}
	struct node *current = head;
	while (current != NULL) {
		printf("Name: %s | ID: %d | Age: %d | GPA: %f\n",
				current->data.name, current->data.id, current->data.age, current->data.gpa);
		current = current->next;
	}
}

void searchStudentByID(int id) {
	struct node *current = head;
	if (head == NULL) {
		printf("List is empty.\n");
		return;
	}
	while (current != NULL) {
		if (id == current->data.id) {
			printf("Name: %s | ID: %d | Age: %d | GPA: %f\n",
					current->data.name, current->data.id, current->data.age, current->data.gpa);
			return;
		}
		current = current->next;
	}
	printf("The student was not found.\n");
}

void updateStudent(int id) {
	struct node *current = head;
	int age;
	char name[50];
	float gpa;

	if (head == NULL) {
		printf("List is empty.\n");
		return;
	}
	while (current != NULL) {
		if (id == current->data.id) {
			printf("Enter new name: ");
			scanf(" %[^\n]", name);
			printf("Enter new age: ");
			scanf("%d", &age);
			printf("Enter new GPA: ");
			scanf("%f", &gpa);

			strncpy(current->data.name, name, sizeof(current->data.name) - 1);
			current->data.name[sizeof(current->data.name) - 1] = '\0';
			current->data.age = age;
			current->data.gpa = gpa;

			printf("Student updated successfully.\n");
			return;
		}
		current = current->next;
	}
	printf("The student was not found.\n");
}

float calculateAverageGPA(void) {
	float sum = 0.0;
	int count = 0;

	if (head == NULL) return 0.0;

	struct node *current = head;
	while (current != NULL) {
		sum += current->data.gpa;
		count++;
		current = current->next;
	}
	return (count > 0) ? (sum / count) : 0.0;
}

void searchHighestGPA(void) {
	if (head == NULL) {
		printf("List is empty.\n");
		return;
	}
	struct node *current = head;
	struct node *highest = head;

	while (current != NULL) {
		if (current->data.gpa > highest->data.gpa) {
			highest = current;
		}
		current = current->next;
	}
	printf("Highest GPA Student -> Name: %s | ID: %d | Age: %d | GPA: %f\n",
			highest->data.name, highest->data.id, highest->data.age, highest->data.gpa);
}

void deleteStudent(int id) {
	if (head == NULL) {
		printf("List is empty.\n");
		return;
	}
	struct node *current = head;
	struct node *prev = NULL;

	while (current != NULL) {
		if (current->data.id == id) {
			if (prev == NULL) {
				head = current->next;
			} else {
				prev->next = current->next;
			}
			free(current);
			printf("Student deleted successfully.\n");
			return;
		}
		prev = current;
		current = current->next;
	}
	printf("Student not found.\n");
}
