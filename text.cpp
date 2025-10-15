#include <stdio.h>
#include <cstdint>

int main() {
    FILE* fp = fopen("traces/yi.trace", "r");
    if (!fp) {
        printf("无法打开 traces/yi.trace 文件！\n");
        return 1;
    }

    char operation;
    uint64_t address;
    int size;

    int result = fscanf(fp, " %c %lx,%d", &operation, &address, &size);

    printf("fscanf 的返回值是: %d\n", result);

    if (result == 3) {
        printf("成功读取了 3 项！\n");
        printf("Operation: %c\n", operation);
        printf("Address: %lx (十进制: %ld)\n", address, address);
        printf("Size: %d\n", size);
    } else {
        printf("读取失败！未能读取 3 项。\n");
    }

    fclose(fp);
    return 0;
}