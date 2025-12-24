#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>

// Структура для узла линейного списка
typedef struct Node {
    int id;                     // Идентификатор элемента
    char name[50];             // Название элемента
    float value;               // Значение элемента
    struct Node* next;         // Указатель на следующий элемент
} Node;

// Глобальные указатели
Node* head = NULL;            // Начало основного списка
Node* list2 = NULL;           // Начало второго списка (для слияния)
Node* current = NULL;         // Текущая позиция
int counter = 1;              // Счетчик для ID
int currentLab = 1;           // Текущая лабораторная (1 или 2)

// Прототипы функций для ЛР1
void printMenuLab1(int selected);
void createStructure();
void deleteStructure();
void writeElement();
void readElement();
void checkEmpty();
void countElements();
void findElement();
void lab1Menu();  // ДОБАВЛЕНО

// Прототипы функций для ЛР2
void printMenuLab2(int selected);
void getOrChangeElement();
void printAllElements();
void findElementByValue();
void getListLength();
void insertElement();
void deleteElement();
void mergeLists();
void splitList();
void copyList();
void makeListEmpty();
void lab2Menu();  // ДОБАВЛЕНО

// Общие функции
void printMainMenu(int selected);
void initializeList(); // НОВАЯ ФУНКЦИЯ: инициализация списка при запуске
Node* createNode(int id, const char* name, float value);
void clearInputBuffer();
int getKey();
int getListSize(Node* list);
void deleteAllLists();

int main() {
    int selected = 1;
    int key;
    
    system("cls");
    
    // Инициализация списка при запуске программы
    initializeList();
    
    while (1) {
        printMainMenu(selected);
        key = getKey();
        
        if (key == 'U' || key == 72) { // Вверх или W
            selected--;
            if (selected < 1) selected = 2;
        }
        else if (key == 'D' || key == 80) { // Вниз или S
            selected++;
            if (selected > 2) selected = 1;
        }
        else if (key == 13) { // Enter
            system("cls");
            if (selected == 1) {
                currentLab = 1;
                lab1Menu();
            } else {
                currentLab = 2;
                lab2Menu();
            }
        }
        else if (key == 27) { // ESC
            deleteAllLists();
            system("cls");
            printf("Программа завершена.\n");
            return 0;
        }
    }
    
    return 0;
}

// Инициализация списка при запуске программы
void initializeList() {
    printf("ИНИЦИАЛИЗАЦИЯ ПРОГРАММЫ\n");
    printf("======================\n\n");
    
    int choice;
    printf("Хотите создать начальный список? (1 - да, 0 - нет): ");
    scanf("%d", &choice);
    clearInputBuffer();
    
    if (choice == 1) {
        int n;
        printf("\nСколько элементов создать в начальном списке? ");
        scanf("%d", &n);
        clearInputBuffer();
        
        if (n > 0) {
            for (int i = 0; i < n; i++) {
                Node* newNode = createNode(counter++, "Элемент", 10.0 * (i + 1));
                
                if (head == NULL) {
                    head = newNode;
                    current = newNode;
                } else {
                    Node* temp = head;
                    while (temp->next != NULL) {
                        temp = temp->next;
                    }
                    temp->next = newNode;
                    current = newNode;
                }
            }
            printf("\nСоздан начальный список с %d элементами.\n", n);
        } else {
            printf("\nСоздан пустой список.\n");
        }
    } else {
        printf("\nБудет использован пустой список.\n");
    }
    
    printf("\nНажмите любую клавишу для продолжения...");
    getKey();
    system("cls");
}

// Главное меню
void printMainMenu(int selected) {
    system("cls");
    
    printf("ЛАБОРАТОРНЫЕ РАБОТЫ ПО СТРУКТУРАМ ДАННЫХ\n");
    printf("========================================\n\n");
    
    if (selected == 1) printf(" -> 1. ЛАБОРАТОРНАЯ 1: Базовые операции\n");
    else printf("    1. ЛАБОРАТОРНАЯ 1: Базовые операции\n");
    
    if (selected == 2) printf(" -> 2. ЛАБОРАТОРНАЯ 2: Расширенные операции\n");
    else printf("    2. ЛАБОРАТОРНАЯ 2: Расширенные операции\n");
    
    printf("\n----------------------------------------\n");
    printf("Стрелки/W/S: выбор, Enter: выполнить\n");
    printf("ESC: выход\n");
    printf("----------------------------------------\n");
    
    printf("\nТекущее состояние:\n");
    printf("Основной список: %d элементов\n", getListSize(head));
    printf("Второй список: %d элементов\n", getListSize(list2));
}

// Меню для ЛР1
void lab1Menu() {
    int selected = 1;
    int menuItems = 7;
    int key;
    
    while (1) {
        printMenuLab1(selected);
        key = getKey();
        
        if (key == 'U' || key == 72) { // Вверх
            selected--;
            if (selected < 1) selected = menuItems;
        }
        else if (key == 'D' || key == 80) { // Вниз
            selected++;
            if (selected > menuItems) selected = 1;
        }
        else if (key == 13) { // Enter
            system("cls");
            switch (selected) {
                case 1: createStructure(); break;
                case 2: deleteStructure(); break;
                case 3: writeElement(); break;
                case 4: readElement(); break;
                case 5: checkEmpty(); break;
                case 6: countElements(); break;
                case 7: findElement(); break;
            }
            printf("\nНажмите любую клавишу...");
            getKey();
            system("cls");
        }
        else if (key == 27) { // ESC - возврат в главное меню
            system("cls");
            return;
        }
    }
}

// Меню для ЛР2
void lab2Menu() {
    int selected = 1;
    int menuItems = 10;
    int key;
    
    while (1) {
        printMenuLab2(selected);
        key = getKey();
        
        if (key == 'U' || key == 72) { // Вверх
            selected--;
            if (selected < 1) selected = menuItems;
        }
        else if (key == 'D' || key == 80) { // Вниз
            selected++;
            if (selected > menuItems) selected = 1;
        }
        else if (key == 13) { // Enter
            system("cls");
            switch (selected) {
                case 1: getOrChangeElement(); break;
                case 2: printAllElements(); break;
                case 3: findElementByValue(); break;
                case 4: getListLength(); break;
                case 5: insertElement(); break;
                case 6: deleteElement(); break;
                case 7: mergeLists(); break;
                case 8: splitList(); break;
                case 9: copyList(); break;
                case 10: makeListEmpty(); break;
            }
            printf("\nНажмите любую клавишу...");
            getKey();
            system("cls");
        }
        else if (key == 27) { // ESC - возврат в главное меню
            system("cls");
            return;
        }
    }
}

// Функция для получения клавиши
int getKey() {
    int ch = getch();
    
    if (ch == 0 || ch == 224) {
        ch = getch();
        if (ch == 72) return 'U';
        if (ch == 80) return 'D';
        return ch;
    }
    
    if (ch == 'w' || ch == 'W') return 'U';
    if (ch == 's' || ch == 'S') return 'D';
    
    return ch;
}

// ============ ЛАБОРАТОРНАЯ 1 ============

void printMenuLab1(int selected) {
    system("cls");
    
    printf("ЛАБОРАТОРНАЯ 1: Базовые операции\n");
    printf("Структура: ID(int) | Название(char[50]) | Значение(float)\n\n");
    
    if (selected == 1) printf(" -> 1. Создание структуры\n");
    else printf("    1. Создание структуры\n");
    
    if (selected == 2) printf(" -> 2. Удаление структуры\n");
    else printf("    2. Удаление структуры\n");
    
    if (selected == 3) printf(" -> 3. Запись элемента в структуру\n");
    else printf("    3. Запись элемента в структуру\n");
    
    if (selected == 4) printf(" -> 4. Чтение элемента из структуры\n");
    else printf("    4. Чтение элемента из структуры\n");
    
    if (selected == 5) printf(" -> 5. Определение пустоты структуры\n");
    else printf("    5. Определение пустоты структуры\n");
    
    if (selected == 6) printf(" -> 6. Определение количества элементов\n");
    else printf("    6. Определение количества элементов\n");
    
    if (selected == 7) printf(" -> 7. Поиск элемента с заданным значением\n");
    else printf("    7. Поиск элемента с заданным значением\n");
    
    printf("\n----------------------------------------\n");
    printf("Стрелки: выбор, Enter: выполнить\n");
    printf("ESC: назад в главное меню\n");
    printf("----------------------------------------\n");
    
    printf("\nСостояние: ");
    if (head == NULL) printf("список пуст\n");
    else printf("%d элементов\n", getListSize(head));
}

// 1. Создание структуры
void createStructure() {
    printf("СОЗДАНИЕ СТРУКТУРЫ\n\n");
    
    if (head != NULL) {
        printf("Список уже существует. Удалите его сначала.\n");
        return;
    }
    
    int n;
    printf("Количество элементов для инициализации (0 для пустого): ");
    scanf("%d", &n);
    clearInputBuffer();
    
    if (n > 0) {
        for (int i = 0; i < n; i++) {
            char name[50];
            float value;
            
            printf("\n--- Элемент %d ---\n", i + 1);
            printf("Введите название: ");
            fgets(name, 50, stdin);
            name[strcspn(name, "\n")] = 0;
            
            printf("Введите значение: ");
            scanf("%f", &value);
            clearInputBuffer();
            
            Node* newNode = createNode(counter++, name, value);
            if (head == NULL) {
                head = newNode;
                current = newNode;
            } else {
                Node* temp = head;
                while (temp->next != NULL) {
                    temp = temp->next;
                }
                temp->next = newNode;
                current = newNode;
            }
        }
        printf("\nСтруктура создана с %d элементами.\n", n);
    } else {
        printf("\nСоздана пустая структура.\n");
    }
}

// 2. Удаление структуры
void deleteStructure() {
    printf("УДАЛЕНИЕ СТРУКТУРЫ\n\n");
    
    if (head == NULL) {
        printf("Структура уже пуста.\n");
        return;
    }
    
    Node* temp = head;
    while (temp != NULL) {
        Node* toDelete = temp;
        temp = temp->next;
        free(toDelete);
    }
    
    head = NULL;
    current = NULL;
    counter = 1;
    printf("Структура полностью удалена.\n");
}

// 3. Запись элемента в структуру
void writeElement() {
    printf("ЗАПИСЬ ЭЛЕМЕНТА В СТРУКТУРУ\n\n");
    
    if (head == NULL) {
        printf("Структура пуста. Создайте новый элемент.\n");
        
        char name[50];
        float value;
        
        printf("Введите название: ");
        fgets(name, 50, stdin);
        name[strcspn(name, "\n")] = 0;
        
        printf("Введите значение: ");
        scanf("%f", &value);
        clearInputBuffer();
        
        Node* newNode = createNode(counter++, name, value);
        head = newNode;
        current = newNode;
        printf("\nЭлемент добавлен как первый.\n");
        return;
    }
    
    char name[50];
    float value;
    
    printf("Добавление нового элемента в конец списка\n");
    printf("Текущий элемент: ID=%d, Название='%s'\n", current->id, current->name);
    printf("Введите название: ");
    fgets(name, 50, stdin);
    name[strcspn(name, "\n")] = 0;
    
    printf("Введите значение: ");
    scanf("%f", &value);
    clearInputBuffer();
    
    Node* newNode = createNode(counter++, name, value);
    
    // Находим конец списка
    Node* temp = head;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = newNode;
    current = newNode;
    
    printf("\nЭлемент успешно добавлен.\n");
}

// 4. Чтение элемента из структуры
void readElement() {
    printf("ЧТЕНИЕ ЭЛЕМЕНТА ИЗ СТРУКТУРЫ\n\n");
    
    if (head == NULL) {
        printf("Структура пуста.\n");
        return;
    }
    
    printf("Выберите способ чтения:\n");
    printf("1. Прочитать текущий элемент\n");
    printf("2. Прочитать элемент по ID\n");
    printf("3. Прочитать элемент по индексу\n");
    printf("4. Вывести все элементы\n");
    printf("Ваш выбор: ");
    
    int choice;
    scanf("%d", &choice);
    clearInputBuffer();
    
    system("cls");
    printf("ЧТЕНИЕ ЭЛЕМЕНТА ИЗ СТРУКТУРЫ\n\n");
    
    switch (choice) {
        case 1: // Текущий элемент
            if (current != NULL) {
                printf("Текущий элемент:\n");
                printf("ID: %d\n", current->id);
                printf("Название: %s\n", current->name);
                printf("Значение: %.2f\n", current->value);
            } else {
                printf("Текущий элемент не установлен.\n");
            }
            break;
            
        case 2: // По ID
            {
                int searchId;
                printf("Введите ID элемента: ");
                scanf("%d", &searchId);
                clearInputBuffer();
                
                Node* temp = head;
                int found = 0;
                
                while (temp != NULL) {
                    if (temp->id == searchId) {
                        printf("\nЭлемент найден:\n");
                        printf("ID: %d\n", temp->id);
                        printf("Название: %s\n", temp->name);
                        printf("Значение: %.2f\n", temp->value);
                        found = 1;
                        break;
                    }
                    temp = temp->next;
                }
                
                if (!found) {
                    printf("Элемент с ID=%d не найден.\n", searchId);
                }
            }
            break;
            
        case 3: // По индексу
            {
                int index;
                printf("Введите индекс элемента (начиная с 1): ");
                scanf("%d", &index);
                clearInputBuffer();
                
                if (index < 1) {
                    printf("Неверный индекс!\n");
                    return;
                }
                
                Node* temp = head;
                int i = 1;
                
                while (temp != NULL && i < index) {
                    temp = temp->next;
                    i++;
                }
                
                if (temp == NULL) {
                    printf("Элемент с индексом %d не найден. Длина списка: %d\n", index, i - 1);
                    return;
                }
                
                printf("\nЭлемент найден:\n");
                printf("ID: %d\n", temp->id);
                printf("Название: %s\n", temp->name);
                printf("Значение: %.2f\n", temp->value);
                current = temp;
            }
            break;
            
        case 4: // Все элементы
            if (head == NULL) {
                printf("Структура пуста.\n");
                return;
            }
            
            printf("Все элементы:\n");
            printf("-------------------------------------------\n");
            printf("| №  | ID    | Значение | Название       |\n");
            printf("-------------------------------------------\n");
            
            Node* temp = head;
            int i = 1;
            
            while (temp != NULL) {
                printf("| %-3d| %-5d | %-8.2f | %-15s |\n", 
                       i, temp->id, temp->value, temp->name);
                temp = temp->next;
                i++;
            }
            
            printf("-------------------------------------------\n");
            printf("Всего элементов: %d\n", i - 1);
            break;
            
        default:
            printf("Неверный выбор!\n");
            break;
    }
}

// 5. Определение пустоты структуры
void checkEmpty() {
    printf("ОПРЕДЕЛЕНИЕ ПУСТОТЫ СТРУКТУРЫ\n\n");
    
    if (head == NULL) {
        printf("Структура ПУСТА.\n");
    } else {
        printf("Структура НЕ ПУСТА.\n");
        printf("Содержит %d элементов.\n", getListSize(head));
    }
}

// 6. Определение количества элементов в структуре
void countElements() {
    printf("ОПРЕДЕЛЕНИЕ КОЛИЧЕСТВА ЭЛЕМЕНТОВ\n\n");
    
    int count = getListSize(head);
    printf("Количество элементов в структуре: %d\n", count);
}

// 7. Поиск элемента с заданным значением
void findElement() {
    printf("ПОИСК ЭЛЕМЕНТА С ЗАДАННЫМ ЗНАЧЕНИЕМ\n\n");
    
    if (head == NULL) {
        printf("Структура пуста.\n");
        return;
    }
    
    printf("Выберите поле для поиска:\n");
    printf("1. По значению (float)\n");
    printf("2. По названию (char)\n");
    printf("3. По ID (int)\n");
    printf("Ваш выбор: ");
    
    int choice;
    scanf("%d", &choice);
    clearInputBuffer();
    
    system("cls");
    printf("ПОИСК ЭЛЕМЕНТА С ЗАДАННЫМ ЗНАЧЕНИЕМ\n\n");
    
    Node* temp = head;
    int found = 0;
    int position = 1;
    
    switch (choice) {
        case 1: // По значению
            {
                float searchValue;
                printf("Введите значение для поиска: ");
                scanf("%f", &searchValue);
                clearInputBuffer();
                
                printf("\nРезультаты поиска (значение = %.2f):\n", searchValue);
                printf("-----------------------------------------\n");
                
                while (temp != NULL) {
                    if (temp->value == searchValue) {
                        printf("%d. ID=%d, Название='%s', Значение=%.2f\n", 
                               position, temp->id, temp->name, temp->value);
                        found = 1;
                    }
                    temp = temp->next;
                    position++;
                }
            }
            break;
            
        case 2: // По названию
            {
                char searchName[50];
                printf("Введите название для поиска: ");
                fgets(searchName, 50, stdin);
                searchName[strcspn(searchName, "\n")] = 0;
                
                printf("\nРезультаты поиска (название = '%s'):\n", searchName);
                printf("-----------------------------------------\n");
                
                while (temp != NULL) {
                    if (strcmp(temp->name, searchName) == 0) {
                        printf("%d. ID=%d, Название='%s', Значение=%.2f\n", 
                               position, temp->id, temp->name, temp->value);
                        found = 1;
                    }
                    temp = temp->next;
                    position++;
                }
            }
            break;
            
        case 3: // По ID
            {
                int searchId;
                printf("Введите ID для поиска: ");
                scanf("%d", &searchId);
                clearInputBuffer();
                
                printf("\nРезультаты поиска (ID = %d):\n", searchId);
                printf("-----------------------------------------\n");
                
                while (temp != NULL) {
                    if (temp->id == searchId) {
                        printf("%d. ID=%d, Название='%s', Значение=%.2f\n", 
                               position, temp->id, temp->name, temp->value);
                        found = 1;
                    }
                    temp = temp->next;
                    position++;
                }
            }
            break;
            
        default:
            printf("Неверный выбор!\n");
            return;
    }
    
    if (!found) {
        printf("Элементы с заданными параметрами не найдены.\n");
    }
}

// ============ ЛАБОРАТОРНАЯ 2 ============

void printMenuLab2(int selected) {
    system("cls");
    
    printf("ЛАБОРАТОРНАЯ 2: Расширенные операции с линейным списком\n\n");
    
    if (selected == 1) printf(" -> 1. Получить/изменить i-й элемент\n");
    else printf("    1. Получить/изменить i-й элемент\n");
    
    if (selected == 2) printf(" -> 2. Напечатать все элементы\n");
    else printf("    2. Напечатать все элементы\n");
    
    if (selected == 3) printf(" -> 3. Найти элемент по значению\n");
    else printf("    3. Найти элемент по значению\n");
    
    if (selected == 4) printf(" -> 4. Определить длину списка\n");
    else printf("    4. Определить длину списка\n");
    
    if (selected == 5) printf(" -> 5. Вставить новый элемент\n");
    else printf("    5. Вставить новый элемент\n");
    
    if (selected == 6) printf(" -> 6. Удалить i-й элемент\n");
    else printf("    6. Удалить i-й элемент\n");
    
    if (selected == 7) printf(" -> 7. Соединить два списка\n");
    else printf("    7. Соединить два списка\n");
    
    if (selected == 8) printf(" -> 8. Разбить список на два\n");
    else printf("    8. Разбить список на два\n");
    
    if (selected == 9) printf(" -> 9. Создать копию списка\n");
    else printf("    9. Создать копию списка\n");
    
    if (selected == 10) printf(" -> 10. Сделать список пустым\n");
    else printf("    10. Сделать список пустым\n");
    
    printf("\n----------------------------------------\n");
    printf("Стрелки: выбор, Enter: выполнить\n");
    printf("ESC: назад в главное меню\n");
    printf("----------------------------------------\n");
    
    printf("\nСостояние основного списка: %d элементов\n", getListSize(head));
    printf("Состояние второго списка: %d элементов\n", getListSize(list2));
}

// 1. Получить значение i-го элемента или изменить i-й элемент
void getOrChangeElement() {
    printf("ПОЛУЧЕНИЕ ИЛИ ИЗМЕНЕНИЕ ЭЛЕМЕНТА\n\n");
    
    if (head == NULL) {
        printf("Список пуст.\n");
        return;
    }
    
    int index;
    printf("Введите индекс элемента (начиная с 1): ");
    scanf("%d", &index);
    clearInputBuffer();
    
    if (index < 1) {
        printf("Неверный индекс!\n");
        return;
    }
    
    Node* temp = head;
    int i = 1;
    
    while (temp != NULL && i < index) {
        temp = temp->next;
        i++;
    }
    
    if (temp == NULL) {
        printf("Элемент с индексом %d не найден. Длина списка: %d\n", index, i - 1);
        return;
    }
    
    printf("\nНайден элемент %d:\n", index);
    printf("ID: %d, Название: '%s', Значение: %.2f\n", 
           temp->id, temp->name, temp->value);
    
    printf("\nХотите изменить элемент? (1 - да, 0 - нет): ");
    int choice;
    scanf("%d", &choice);
    clearInputBuffer();
    
    if (choice == 1) {
        printf("Введите новое название: ");
        fgets(temp->name, 50, stdin);
        temp->name[strcspn(temp->name, "\n")] = 0;
        
        printf("Введите новое значение: ");
        scanf("%f", &(temp->value));
        clearInputBuffer();
        
        printf("Элемент успешно изменен.\n");
        current = temp;
    }
}

// 2. Напечатать элемент списка в порядке их расположения
void printAllElements() {
    printf("ВЫВОД ВСЕХ ЭЛЕМЕНТОВ СПИСКА\n\n");
    
    if (head == NULL) {
        printf("Список пуст.\n");
        return;
    }
    
    printf("Линейный односвязный список:\n");
    printf("-------------------------------------------\n");
    printf("| №  | ID    | Значение | Название       |\n");
    printf("-------------------------------------------\n");
    
    Node* temp = head;
    int i = 1;
    
    while (temp != NULL) {
        printf("| %-3d| %-5d | %-8.2f | %-15s |\n", 
               i, temp->id, temp->value, temp->name);
        temp = temp->next;
        i++;
    }
    
    printf("-------------------------------------------\n");
    printf("Всего элементов: %d\n", i - 1);
}

// 3. Найти в списке элемент с заданным значением
void findElementByValue() {
    printf("ПОИСК ЭЛЕМЕНТА ПО ЗНАЧЕНИЮ\n\n");
    
    if (head == NULL) {
        printf("Список пуст.\n");
        return;
    }
    
    printf("Введите значение для поиска: ");
    float searchValue;
    scanf("%f", &searchValue);
    clearInputBuffer();
    
    printf("\nРезультаты поиска (значение = %.2f):\n", searchValue);
    printf("-----------------------------------------\n");
    
    Node* temp = head;
    int found = 0;
    int position = 1;
    
    while (temp != NULL) {
        if (temp->value == searchValue) {
            printf("%d. ID=%d, Название='%s', Значение=%.2f\n", 
                   position, temp->id, temp->name, temp->value);
            found = 1;
        }
        temp = temp->next;
        position++;
    }
    
    if (!found) {
        printf("Элементы с заданным значением не найдены.\n");
    }
}

// 4. Определить длину списка
void getListLength() {
    printf("ОПРЕДЕЛЕНИЕ ДЛИНЫ СПИСКА\n\n");
    
    int length = getListSize(head);
    printf("Длина списка: %d элементов\n", length);
}

// 5. Вставить новый элемент
void insertElement() {
    printf("ВСТАВКА НОВОГО ЭЛЕМЕНТА\n\n");
    
    char name[50];
    float value;
    
    printf("Введите название нового элемента: ");
    fgets(name, 50, stdin);
    name[strcspn(name, "\n")] = 0;
    
    printf("Введите значение нового элемента: ");
    scanf("%f", &value);
    clearInputBuffer();
    
    Node* newNode = createNode(counter++, name, value);
    
    if (head == NULL) {
        head = newNode;
        current = newNode;
        printf("\nЭлемент добавлен в пустой список.\n");
        return;
    }
    
    printf("\nКуда вставить элемент?\n");
    printf("1. Вставить после i-го элемента\n");
    printf("2. Вставить перед i-м элементом\n");
    printf("3. Вставить в начало\n");
    printf("4. Вставить в конец\n");
    printf("Ваш выбор: ");
    
    int choice;
    scanf("%d", &choice);
    clearInputBuffer();
    
    system("cls");
    printf("ВСТАВКА НОВОГО ЭЛЕМЕНТА\n\n");
    
    switch (choice) {
        case 1: // После i-го элемента
            {
                int index;
                printf("Введите индекс элемента, после которого вставить: ");
                scanf("%d", &index);
                clearInputBuffer();
                
                if (index < 1) {
                    printf("Неверный индекс!\n");
                    free(newNode);
                    return;
                }
                
                Node* temp = head;
                int i = 1;
                
                while (temp != NULL && i < index) {
                    temp = temp->next;
                    i++;
                }
                
                if (temp == NULL) {
                    printf("Элемент с индексом %d не найден.\n", index);
                    free(newNode);
                    return;
                }
                
                newNode->next = temp->next;
                temp->next = newNode;
                printf("Элемент вставлен после элемента %d.\n", index);
            }
            break;
            
        case 2: // Перед i-м элементом
            {
                int index;
                printf("Введите индекс элемента, перед которым вставить: ");
                scanf("%d", &index);
                clearInputBuffer();
                
                if (index < 1) {
                    printf("Неверный индекс!\n");
                    free(newNode);
                    return;
                }
                
                if (index == 1) {
                    newNode->next = head;
                    head = newNode;
                    printf("Элемент вставлен в начало списка.\n");
                } else {
                    Node* temp = head;
                    int i = 1;
                    
                    while (temp != NULL && i < index - 1) {
                        temp = temp->next;
                        i++;
                    }
                    
                    if (temp == NULL) {
                        printf("Элемент с индексом %d не найден.\n", index);
                        free(newNode);
                        return;
                    }
                    
                    newNode->next = temp->next;
                    temp->next = newNode;
                    printf("Элемент вставлен перед элементом %d.\n", index);
                }
            }
            break;
            
        case 3: // В начало
            newNode->next = head;
            head = newNode;
            printf("Элемент вставлен в начало списка.\n");
            break;
            
        case 4: // В конец
            {
                Node* temp = head;
                while (temp->next != NULL) {
                    temp = temp->next;
                }
                temp->next = newNode;
                printf("Элемент вставлен в конец списка.\n");
            }
            break;
            
        default:
            printf("Неверный выбор!\n");
            free(newNode);
            return;
    }
    
    current = newNode;
}

// 6. Удалить i-й элемент
void deleteElement() {
    printf("УДАЛЕНИЕ ЭЛЕМЕНТА\n\n");
    
    if (head == NULL) {
        printf("Список пуст.\n");
        return;
    }
    
    int index;
    printf("Введите индекс элемента для удаления (начиная с 1): ");
    scanf("%d", &index);
    clearInputBuffer();
    
    if (index < 1) {
        printf("Неверный индекс!\n");
        return;
    }
    
    if (index == 1) {
        Node* toDelete = head;
        head = head->next;
        printf("Удален элемент: ID=%d, Название='%s', Значение=%.2f\n", 
               toDelete->id, toDelete->name, toDelete->value);
        free(toDelete);
        
        if (head == NULL) {
            current = NULL;
        }
        return;
    }
    
    Node* temp = head;
    Node* prev = NULL;
    int i = 1;
    
    while (temp != NULL && i < index) {
        prev = temp;
        temp = temp->next;
        i++;
    }
    
    if (temp == NULL) {
        printf("Элемент с индексом %d не найден.\n", index);
        return;
    }
    
    prev->next = temp->next;
    printf("Удален элемент: ID=%d, Название='%s', Значение=%.2f\n", 
           temp->id, temp->name, temp->value);
    free(temp);
}

// 7. Соединить два линейных списка в 1
void mergeLists() {
    printf("ОБЪЕДИНЕНИЕ ДВУХ СПИСКОВ\n\n");
    
    // Создаем второй список если его нет
    if (list2 == NULL) {
        printf("Создание второго списка...\n");
        for (int i = 0; i < 3; i++) {
            Node* newNode = createNode(counter++, "Элемент списка 2", 200.0 + i);
            
            if (list2 == NULL) {
                list2 = newNode;
            } else {
                Node* temp = list2;
                while (temp->next != NULL) {
                    temp = temp->next;
                }
                temp->next = newNode;
            }
        }
        printf("Второй список создан с 3 элементами.\n");
    }
    
    if (head == NULL) {
        head = list2;
        printf("Первый список был пуст. Теперь содержит элементы второго списка.\n");
        list2 = NULL;
    } else {
        Node* temp = head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = list2;
        printf("Второй список присоединен к концу первого.\n");
        list2 = NULL;
    }
}

// 8. Разбить список на 2
void splitList() {
    printf("РАЗДЕЛЕНИЕ СПИСКА НА ДВА\n\n");
    
    if (head == NULL) {
        printf("Список пуст.\n");
        return;
    }
    
    int size = getListSize(head);
    if (size < 2) {
        printf("Список слишком мал для разделения (нужно минимум 2 элемента).\n");
        return;
    }
    
    printf("Текущая длина списка: %d элементов\n", size);
    int splitIndex;
    printf("Введите позицию для разделения (от 1 до %d): ", size - 1);
    scanf("%d", &splitIndex);
    clearInputBuffer();
    
    if (splitIndex < 1 || splitIndex >= size) {
        printf("Неверная позиция для разделения!\n");
        return;
    }
    
    Node* temp = head;
    Node* prev = NULL;
    int i = 1;
    
    while (temp != NULL && i <= splitIndex) {
        prev = temp;
        temp = temp->next;
        i++;
    }
    
    // Создаем второй список
    list2 = temp;
    
    // Обрываем первый список
    if (prev != NULL) {
        prev->next = NULL;
    }
    
    printf("Список разделен на две части:\n");
    printf("Первый список: %d элементов\n", splitIndex);
    printf("Второй список: %d элементов\n", getListSize(list2));
}

// 9. Создать копию списка
void copyList() {
    printf("СОЗДАНИЕ КОПИИ СПИСКА\n\n");
    
    if (head == NULL) {
        printf("Исходный список пуст. Нечего копировать.\n");
        return;
    }
    
    // Создаем копию во второй список
    if (list2 != NULL) {
        // Очищаем существующий второй список
        Node* temp = list2;
        while (temp != NULL) {
            Node* toDelete = temp;
            temp = temp->next;
            free(toDelete);
        }
        list2 = NULL;
    }
    
    Node* original = head;
    Node* copyTail = NULL;
    
    while (original != NULL) {
        Node* newNode = createNode(counter++, original->name, original->value);
        
        if (list2 == NULL) {
            list2 = newNode;
            copyTail = newNode;
        } else {
            copyTail->next = newNode;
            copyTail = newNode;
        }
        
        original = original->next;
    }
    
    printf("Копия списка создана успешно во втором списке.\n");
    printf("Исходный список: %d элементов\n", getListSize(head));
    printf("Копия: %d элементов\n", getListSize(list2));
}

// 10. Сделать список пустым
void makeListEmpty() {
    printf("ОЧИСТКА СПИСКА\n\n");
    
    if (head == NULL) {
        printf("Список уже пуст.\n");
        return;
    }
    
    Node* temp = head;
    
    printf("Удаление всех элементов...\n");
    while (temp != NULL) {
        Node* toDelete = temp;
        temp = temp->next;
        printf("Удален элемент ID=%d\n", toDelete->id);
        free(toDelete);
    }
    
    head = NULL;
    current = NULL;
    printf("\nСписок очищен.\n");
}

// ============ ОБЩИЕ ФУНКЦИИ ============

// Создание узла
Node* createNode(int id, const char* name, float value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    if (newNode == NULL) {
        printf("Ошибка выделения памяти!\n");
        return NULL;
    }
    newNode->id = id;
    strncpy(newNode->name, name, 49);
    newNode->name[49] = '\0';
    newNode->value = value;
    newNode->next = NULL;
    return newNode;
}

// Получение размера списка
int getListSize(Node* list) {
    int size = 0;
    Node* temp = list;
    while (temp != NULL) {
        size++;
        temp = temp->next;
    }
    return size;
}

// Удаление всех списков
void deleteAllLists() {
    // Удаляем основной список
    Node* temp = head;
    while (temp != NULL) {
        Node* toDelete = temp;
        temp = temp->next;
        free(toDelete);
    }
    head = NULL;
    
    // Удаляем второй список
    temp = list2;
    while (temp != NULL) {
        Node* toDelete = temp;
        temp = temp->next;
        free(toDelete);
    }
    list2 = NULL;
    
    current = NULL;
    counter = 1;
}

// Очистка буфера ввода
void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}
