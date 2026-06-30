#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_PATIENTS 100
#define MAX_DOCTORS 4
#define STR_LEN 100

// Структура для представления информации о враче
typedef struct {
    char name[STR_LEN];
    char specialty[STR_LEN];
} Doctor;

// Структура для представления информации о пациенте
typedef struct {
    char name[STR_LEN];
    char passport[STR_LEN];
    int age;
    char phone[STR_LEN];
    char assigned_doctor[STR_LEN];
} Patient;

// Функция для очистки буфера ввода (предотвращает зависания при переходе от чисел к строкам)
void clear_input_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Вспомогательная функция для безопасного чтения строки с удалением символа новой строки
void read_string(char *buffer, int max_len) {
    if (fgets(buffer, max_len, stdin) != NULL) {
        // Заменяем символ переноса строки на терминальный ноль
        buffer[strcspn(buffer, "\n")] = '\0';
    }
}

int main() {
    // Предзаполненный список доступных докторов
    Doctor doctors[MAX_DOCTORS] = {
        {"Иванов Иван Иванович", "Кардиолог"},
        {"Петрова Ольга Васильевна", "Невролог"},
        {"Сидоров Алексей Петрович", "Хирург"},
        {"Смирнова Анна Сергеевна", "Педиатр"}
    };

    // Статический массив для хранения пациентов и счетчик
    Patient patients[MAX_PATIENTS];
    int patient_count = 0;
    int choice;

    while (1) {
        printf("\n===== МЕНЮ УПРАВЛЕНИЯ БОЛЬНИЦЕЙ =====\n");
        printf("1. Регистрация нового пациента\n");
        printf("2. Просмотр списка доступных докторов\n");
        printf("3. Назначение доктора для пациента\n");
        printf("4. Вывод полной базы данных пациентов\n");
        printf("5. Выход из программы\n");
        printf("Выберите пункт меню: ");

        // Проверка корректности ввода пункта меню
        if (scanf("%d", &choice) != 1) {
            printf("Ошибка ввода. Пожалуйста, введите число от 1 до 5.\n");
            clear_input_buffer();
            continue;
        }
        clear_input_buffer(); // Очищаем буфер после считывания числа

        switch (choice) {
            case 1: {
                // Регистрация нового пациента
                if (patient_count >= MAX_PATIENTS) {
                    printf("Ошибка: База данных пациентов переполнена.\n");
                    break;
                }

                Patient new_patient;

                printf("Введите ФИО пациента: ");
                read_string(new_patient.name, STR_LEN);

                printf("Введите номер паспорта (серия и номер): ");
                read_string(new_patient.passport, STR_LEN);

                printf("Введите возраст пациента: ");
                while (scanf("%d", &new_patient.age) != 1 || new_patient.age <= 0) {
                    printf("Некорректный возраст. Попробуйте снова: ");
                    clear_input_buffer();
                }
                clear_input_buffer();

                printf("Введите контактный телефон: ");
                read_string(new_patient.phone, STR_LEN);

                // По умолчанию врач не назначен
                strcpy(new_patient.assigned_doctor, "Не назначен");

                // Сохранение в массив
                patients[patient_count] = new_patient;
                patient_count++;

                printf("Пациент успешно зарегистрирован в базе данных.\n");
                break;
            }

            case 2: {
                // Просмотр списка докторов
                printf("\n--- Список доступных специалистов ---\n");
                for (int i = 0; i < MAX_DOCTORS; i++) {
                    printf("%d. Врач: %s | Специальность: %s\n", 
                           i + 1, doctors[i].name, doctors[i].specialty);
                }
                break;
            }

            case 3: {
                // Назначение врача
                if (patient_count == 0) {
                    printf("База данных пациентов пуста. Сначала зарегистрируйте пациента.\n");
                    break;
                }

                char search_passport[STR_LEN];
                printf("Введите номер паспорта пациента для поиска: ");
                read_string(search_passport, STR_LEN);

                int patient_index = -1;
                // Линейный поиск пациента по паспорту
                for (int i = 0; i < patient_count; i++) {
                    if (strcmp(patients[i].passport, search_passport) == 0) {
                        patient_index = i;
                        break;
                    }
                }

                if (patient_index == -1) {
                    printf("Пациент с указанным номером паспорта не найден.\n");
                } else {
                    printf("Пациент найден: %s\n", patients[patient_index].name);
                    printf("Текущий лечащий врач: %s\n\n", patients[patient_index].assigned_doctor);

                    // Отображение списка врачей для выбора
                    printf("Выберите врача для назначения:\n");
                    for (int i = 0; i < MAX_DOCTORS; i++) {
                        printf("%d. %s (%s)\n", i + 1, doctors[i].name, doctors[i].specialty);
                    }
                    printf("Введите номер врача (1-%d): ", MAX_DOCTORS);

                    int doc_choice;
                    while (scanf("%d", &doc_choice) != 1 || doc_choice < 1 || doc_choice > MAX_DOCTORS) {
                        printf("Некорректный выбор. Пожалуйста, введите число от 1 до %d: ", MAX_DOCTORS);
                        clear_input_buffer();
                    }
                    clear_input_buffer();

                    // Копирование ФИО выбранного врача в структуру пациента
                    strcpy(patients[patient_index].assigned_doctor, doctors[doc_choice - 1].name);
                    printf("Врач %s успешно назначен пациенту %s.\n", 
                           doctors[doc_choice - 1].name, patients[patient_index].name);
                }
                break;
            }

            case 4: {
                // Вывод базы данных пациентов
                if (patient_count == 0) {
                    printf("База данных зарегистрированных пациентов пуста.\n");
                } else {
                    printf("\n--- База данных пациентов (Всего: %d) ---\n", patient_count);
                    for (int i = 0; i < patient_count; i++) {
                        printf("Пациент №%d\n", i + 1);
                        printf("  ФИО:          %s\n", patients[i].name);
                        printf("  Паспорт:      %s\n", patients[i].passport);
                        printf("  Возраст:      %d\n", patients[i].age);
                        printf("  Телефон:      %s\n", patients[i].phone);
                        printf("  Лечащий врач: %s\n", patients[i].assigned_doctor);
                        printf("----------------------------------------\n");
                    }
                }
                break;
            }

            case 5: {
                // Выход из программы
                printf("Выход из системы. Программа завершена.\n");
                return 0;
            }

            default: {
                printf("Неверный выбор. Пожалуйста, выберите существующий пункт меню.\n");
                break;
            }
        }
    }

    return 0;
}