#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 100
#define NAME_LEN 64
#define DATA_FILE "students.csv"

typedef struct {
    int id;
    char name[NAME_LEN];
    double gpa;
} Student;

static void clear_input_buffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

static void trim_newline(char *str) {
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }
}

static int find_student_index(const Student list[], int count, int id) {
    for (int i = 0; i < count; i++) {
        if (list[i].id == id) {
            return i;
        }
    }
    return -1;
}

static void add_student(Student list[], int *count) {
    if (*count >= MAX_STUDENTS) {
        printf("Danh sach da day (%d sinh vien).\n", MAX_STUDENTS);
        return;
    }

    Student s;
    printf("Nhap ma sinh vien (so nguyen): ");
    if (scanf("%d", &s.id) != 1) {
        printf("Ma sinh vien khong hop le.\n");
        clear_input_buffer();
        return;
    }
    clear_input_buffer();

    if (find_student_index(list, *count, s.id) != -1) {
        printf("Ma sinh vien %d da ton tai.\n", s.id);
        return;
    }

    printf("Nhap ho ten: ");
    if (fgets(s.name, NAME_LEN, stdin) == NULL) {
        return;
    }
    trim_newline(s.name);
    if (strlen(s.name) == 0) {
        printf("Ten khong duoc de trong.\n");
        return;
    }

    printf("Nhap diem GPA (0.0 - 4.0): ");
    if (scanf("%lf", &s.gpa) != 1 || s.gpa < 0.0 || s.gpa > 4.0) {
        printf("GPA khong hop le.\n");
        clear_input_buffer();
        return;
    }
    clear_input_buffer();

    list[*count] = s;
    (*count)++;
    printf("Da them sinh vien thanh cong!\n");
}

static void list_students(const Student list[], int count) {
    if (count == 0) {
        printf("Chua co sinh vien nao trong danh sach.\n");
        return;
    }

    printf("\n%-8s | %-30s | %-6s\n", "ID", "Ho ten", "GPA");
    printf("---------+--------------------------------+-------\n");
    for (int i = 0; i < count; i++) {
        printf("%-8d | %-30s | %.2f\n", list[i].id, list[i].name, list[i].gpa);
    }
}

static void search_student(const Student list[], int count) {
    int id;
    printf("Nhap ma sinh vien can tim: ");
    if (scanf("%d", &id) != 1) {
        printf("Ma sinh vien khong hop le.\n");
        clear_input_buffer();
        return;
    }
    clear_input_buffer();

    int idx = find_student_index(list, count, id);
    if (idx == -1) {
        printf("Khong tim thay sinh vien co ID %d.\n", id);
    } else {
        printf("Tim thay: ID=%d | Ten=%s | GPA=%.2f\n",
               list[idx].id, list[idx].name, list[idx].gpa);
    }
}

static void show_statistics(const Student list[], int count) {
    if (count == 0) {
        printf("Chua co du lieu de thong ke.\n");
        return;
    }

    double sum = 0.0;
    int top_idx = 0;
    for (int i = 0; i < count; i++) {
        sum += list[i].gpa;
        if (list[i].gpa > list[top_idx].gpa) {
            top_idx = i;
        }
    }

    printf("Tong so sinh vien: %d\n", count);
    printf("GPA trung binh: %.2f\n", sum / count);
    printf("Sinh vien diem cao nhat: %s (ID %d, GPA %.2f)\n",
           list[top_idx].name, list[top_idx].id, list[top_idx].gpa);
}

static void save_to_file(const Student list[], int count) {
    FILE *fp = fopen(DATA_FILE, "w");
    if (!fp) {
        printf("Khong the mo file %s de ghi.\n", DATA_FILE);
        return;
    }
    for (int i = 0; i < count; i++) {
        fprintf(fp, "%d,%s,%.2f\n", list[i].id, list[i].name, list[i].gpa);
    }
    fclose(fp);
    printf("Da luu %d sinh vien vao %s.\n", count, DATA_FILE);
}

static int load_from_file(Student list[]) {
    FILE *fp = fopen(DATA_FILE, "r");
    if (!fp) {
        return 0;
    }
    int count = 0;
    char line[128];
    while (count < MAX_STUDENTS && fgets(line, sizeof(line), fp) != NULL) {
        Student s;
        if (sscanf(line, "%d,%63[^,],%lf", &s.id, s.name, &s.gpa) == 3) {
            list[count++] = s;
        }
    }
    fclose(fp);
    return count;
}

int main(void) {
    Student students[MAX_STUDENTS];
    int count = load_from_file(students);
    int choice = -1;

    while (choice != 0) {
        printf("\n=== QUAN LY SINH VIEN (C) ===\n");
        printf("1. Them sinh vien\n");
        printf("2. Hien thi danh sach\n");
        printf("3. Tim kiem theo ID\n");
        printf("4. Thong ke GPA\n");
        printf("5. Luu file CSV\n");
        printf("0. Thoat\n");
        printf("Chon chuc nang: ");

        if (scanf("%d", &choice) != 1) {
            printf("Vui long nhap so.\n");
            clear_input_buffer();
            continue;
        }
        clear_input_buffer();

        switch (choice) {
            case 1:
                add_student(students, &count);
                break;
            case 2:
                list_students(students, count);
                break;
            case 3:
                search_student(students, count);
                break;
            case 4:
                show_statistics(students, count);
                break;
            case 5:
                save_to_file(students, count);
                break;
            case 0:
                printf("Tam biet!\n");
                break;
            default:
                printf("Lua chon khong hop le.\n");
        }
    }
    return 0;
}
