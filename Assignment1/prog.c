#include <stdio.h>
#include <string.h>

// حجم صغير للتأكد من حالة overflow
#define SIZE 5

// تعريف هيكل الـ Circular Buffer
typedef struct {
    char buffer[SIZE];
    int head;   // مكان الكتابة
    int tail;   // مكان القراءة
    int count;  // عدد العناصر الموجودة
} CircularBuffer;

// تهيئة المخزن
void init(CircularBuffer *cb) {
    cb->head = 0;
    cb->tail = 0;
    cb->count = 0;
}

// التحقق إذا المخزن ممتلئ
int isFull(CircularBuffer *cb) {
    return cb->count == SIZE;
}

// التحقق إذا المخزن فارغ
int isEmpty(CircularBuffer *cb) {
    return cb->count == 0;
}

// إدخال عنصر إلى المخزن
void write(CircularBuffer *cb, char data) {
    if (isFull(cb)) {
        printf("Buffer Overflow\n");
        return;
    }

    cb->buffer[cb->head] = data;
    cb->head = (cb->head + 1) % SIZE; // الرجوع للبداية عند الوصول للنهاية
    cb->count++;
}

// قراءة عنصر من المخزن
char readBuffer(CircularBuffer *cb) {
    if (isEmpty(cb)) {
        printf("Buffer Underflow\n");
        return '\0';
    }

    char data = cb->buffer[cb->tail];
    cb->tail = (cb->tail + 1) % SIZE; // نفس فكرة الدوران
    cb->count--;

    return data;
}

int main() {
    CircularBuffer cb;
    init(&cb);

    char name[50];

    // إدخال الاسم
    printf("Enter your name: ");
    scanf("%s", name);

    // إضافة النص المطلوب
    strcat(name, "CE-ESY");

    // إدخال الأحرف إلى الـ buffer
    for (int i = 0; i < strlen(name); i++) {
        write(&cb, name[i]);
    }

    // قراءة وطباعة البيانات
    printf("Output: ");
    while (!isEmpty(&cb)) {
        printf("%c", readBuffer(&cb));
    }

    printf("\n");

    return 0;
}
