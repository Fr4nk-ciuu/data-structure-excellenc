/*
 * ============================================================================
 *   奶茶店点单系统  ——  数据结构课程设计
 *   综合应用：链表 / 队列 / 栈 / 查找 / 排序 / 树
 *   作者：陈嘉烨   班级：F250117   学号：F25090211
 * ============================================================================
 *   功能菜单：
 *     1. 查看菜单      （链表遍历）
 *     2. 添加/删除饮品 （链表增删）
 *     3. 点单          （订单进队列）
 *     4. 出餐          （队列出队，先点先做）
 *     5. 撤销上一步    （栈）
 *     6. 查找饮品      （按名字查找）
 *     7. 销量排行榜    （排序）
 *     8. 按分类看菜单  （树遍历）
 *     0. 退出
 * ============================================================================
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 20      /* 单个订单最多饮品种类数 */
#define MAX_NAME  50      /* 名称最大长度 */
#define MAX_CAT   30      /* 分类最大长度 */

/* ============================ 一、数据结构定义 ============================ */

/* 1. 饮品节点（单链表）—— 用于管理菜单 */
typedef struct Drink {
    int   id;                   /* 饮品编号 */
    char  name[MAX_NAME];       /* 饮品名称 */
    char  category[MAX_CAT];    /* 分类，如"奶茶""果茶""咖啡" */
    float price;                /* 单价 */
    int   sales;                /* 销量（出餐时累加） */
    struct Drink *next;         /* 后继指针 */
} Drink;

/* 2. 订单条目 */
typedef struct {
    int   drinkId;
    char  name[MAX_NAME];
    int   quantity;             /* 点了几杯 */
    float price;                /* 单价 */
} OrderItem;

/* 3. 订单节点（队列节点）—— 用于点单/出餐 */
typedef struct Order {
    int   orderId;              /* 订单号 */
    char  customer[MAX_NAME];   /* 顾客名 */
    OrderItem items[MAX_ITEMS]; /* 该订单的饮品列表 */
    int   itemCount;            /* 饮品种数 */
    float total;                /* 总价 */
    struct Order *next;         /* 后继指针 */
} Order;

/* 4. 操作类型（用于撤销栈） */
typedef enum {
    OP_ADD_DRINK,               /* 添加了饮品 */
    OP_DEL_DRINK,               /* 删除了饮品 */
    OP_PLACE_ORDER,             /* 下了订单 */
    OP_SERVE_ORDER              /* 出了餐 */
} OpType;

/* 5. 操作节点（栈）—— 用于撤销上一步 */
typedef struct Operation {
    OpType type;                /* 操作类型 */
    Drink  drinkBackup;         /* 饮品备份（撤销增删用） */
    Order  orderBackup;         /* 订单备份（撤销点单/出餐用） */
    struct Operation *next;     /* 栈的链式存储 */
} Operation;

/* 6. 分类节点（二叉搜索树）—— 用于按分类查看菜单 */
typedef struct CategoryNode {
    char  name[MAX_CAT];        /* 分类名 */
    int   count;                /* 该分类下饮品数量 */
    struct CategoryNode *left, *right;
} CategoryNode;

/* ============================ 二、全局变量 ============================ */
Drink         *menuHead = NULL;     /* 菜单链表头指针 */
Order         *queueFront = NULL;   /* 订单队列队首 */
Order         *queueRear  = NULL;   /* 订单队列队尾 */
Operation     *opTop = NULL;        /* 操作栈顶 */
CategoryNode  *catRoot = NULL;      /* 分类树根节点 */
int           nextDrinkId = 1;      /* 下一个饮品编号 */
int           nextOrderId = 1;      /* 下一个订单编号 */

/* ============================ 三、辅助函数 ============================ */

/* 去除字符串末尾的换行符 */
void trim(char *s) {
    s[strcspn(s, "\r\n")] = 0;
}

/* 读取一行字符串（安全版） */
void readLine(char *buf, int size) {
    fgets(buf, size, stdin);
    trim(buf);
}

/* ---------- 分类树（BST）操作 ---------- */

/* 向分类树插入一个分类名（按名称作为关键字），返回（子）树根 */
CategoryNode* insertCategory(CategoryNode *root, const char *name) {
    if (root == NULL) {
        CategoryNode *n = (CategoryNode*)malloc(sizeof(CategoryNode));
        if (n == NULL) { printf("内存分配失败！\n"); return NULL; }
        strcpy(n->name, name);
        n->count = 0;
        n->left = n->right = NULL;
        return n;
    }
    int cmp = strcmp(name, root->name);
    if (cmp == 0) return root;          /* 已存在 */
    else if (cmp < 0) root->left  = insertCategory(root->left,  name);
    else              root->right = insertCategory(root->right, name);
    return root;
}

/* 在分类树中查找某个分类节点 */
CategoryNode* findCategory(CategoryNode *root, const char *name) {
    while (root) {
        int cmp = strcmp(name, root->name);
        if (cmp == 0) return root;
        root = (cmp < 0) ? root->left : root->right;
    }
    return NULL;
}

/* 打印单个分类下的所有饮品（供中序遍历回调使用） */
void printCategory(CategoryNode *n) {
    printf("\n  【%s】（%d 款）\n", n->name, n->count);
    Drink *d = menuHead;
    int found = 0;
    while (d) {
        if (strcmp(d->category, n->name) == 0) {
            printf("     %-4d %-18s ¥%-6.2f  销量:%d\n", d->id, d->name, d->price, d->sales);
            found = 1;
        }
        d = d->next;
    }
    if (!found) printf("     （暂无饮品）\n");
}

/* 中序遍历分类树（按分类名升序输出） */
void inorderCategory(CategoryNode *root, void (*visit)(CategoryNode*)) {
    if (root == NULL) return;
    inorderCategory(root->left, visit);
    visit(root);
    inorderCategory(root->right, visit);
}

/* 重新统计每个分类的饮品数量（菜单变动后调用） */
void refreshCategoryCounts() {
    /* 显式中序遍历把每个节点 count 清零 */
    CategoryNode *stack[128];
    int top = 0;
    CategoryNode *cur = catRoot;
    while (cur || top) {
        while (cur) { stack[top++] = cur; cur = cur->left; }
        cur = stack[--top];
        cur->count = 0;
        cur = cur->right;
    }
    /* 遍历菜单链表，为每个饮品的分类计数 +1 */
    Drink *d = menuHead;
    while (d) {
        CategoryNode *cn = findCategory(catRoot, d->category);
        if (cn) cn->count++;
        d = d->next;
    }
}

/* ---------- 操作栈操作 ---------- */

/* 压入一个操作（撤销记录） */
void pushOp(OpType type, const Drink *db, const Order *ob) {
    Operation *op = (Operation*)malloc(sizeof(Operation));
    if (op == NULL) { printf("内存分配失败！\n"); return; }
    op->type = type;
    if (db) op->drinkBackup = *db; else memset(&op->drinkBackup, 0, sizeof(Drink));
    if (ob) op->orderBackup = *ob; else memset(&op->orderBackup, 0, sizeof(Order));
    op->next = opTop;
    opTop = op;
}

/* 弹出一个操作（返回 1 成功，0 栈空） */
int popOp(Operation *out) {
    if (opTop == NULL) return 0;
    *out = *opTop;
    Operation *tmp = opTop;
    opTop = opTop->next;
    free(tmp);
    return 1;
}

/* ---------- 菜单链表辅助 ---------- */

/* 按编号查找饮品，返回指针，找不到返回 NULL */
Drink* findDrinkById(int id) {
    Drink *d = menuHead;
    while (d) {
        if (d->id == id) return d;
        d = d->next;
    }
    return NULL;
}

/* ============================ 四、功能函数 ============================ */

/* 功能1：查看菜单（链表遍历） */
void displayMenu() {
    if (menuHead == NULL) {
        printf("\n  菜单是空的，请先添加饮品。\n\n");
        return;
    }
    printf("\n========== 菜单列表 ==========\n");
    printf("  %-4s %-18s %-8s %-8s %s\n", "编号", "名称", "分类", "单价", "销量");
    printf("  ----------------------------------------------------\n");
    Drink *d = menuHead;
    while (d) {
        printf("  %-4d %-18s %-8s ¥%-6.2f %d\n",
               d->id, d->name, d->category, d->price, d->sales);
        d = d->next;
    }
    printf("==============================\n\n");
}

/* 功能2：添加饮品（链表尾插 + 分类树更新 + 操作入栈） */
void addDrink() {
    char name[MAX_NAME], category[MAX_CAT];
    float price;

    printf("请输入饮品名称：");
    readLine(name, MAX_NAME);
    if (strlen(name) == 0) { printf("名称不能为空！\n"); return; }

    printf("请输入分类（如 奶茶/果茶/咖啡）：");
    readLine(category, MAX_CAT);
    if (strlen(category) == 0) { printf("分类不能为空！\n"); return; }

    printf("请输入单价：");
    if (scanf("%f", &price) != 1 || price <= 0) {
        printf("单价非法！\n"); while (getchar() != '\n'); return;
    }
    while (getchar() != '\n');

    /* 创建新节点 */
    Drink *nd = (Drink*)malloc(sizeof(Drink));
    if (nd == NULL) { printf("内存分配失败！\n"); return; }
    nd->id = nextDrinkId++;
    strcpy(nd->name, name);
    strcpy(nd->category, category);
    nd->price = price;
    nd->sales = 0;
    nd->next = NULL;

    /* 尾插法 */
    if (menuHead == NULL) menuHead = nd;
    else {
        Drink *t = menuHead;
        while (t->next) t = t->next;
        t->next = nd;
    }

    /* 更新分类树 */
    catRoot = insertCategory(catRoot, category);
    refreshCategoryCounts();

    /* 入栈，用于撤销 */
    pushOp(OP_ADD_DRINK, nd, NULL);

    printf("添加成功！编号 %d：%s（%s）¥%.2f\n", nd->id, nd->name, nd->category, nd->price);
}

/* 功能2：删除饮品（链表删除 + 操作入栈） */
void deleteDrink() {
    int id;
    printf("请输入要删除的饮品编号：");
    if (scanf("%d", &id) != 1) { printf("输入非法！\n"); while (getchar() != '\n'); return; }
    while (getchar() != '\n');

    Drink *prev = NULL, *cur = menuHead;
    while (cur && cur->id != id) { prev = cur; cur = cur->next; }
    if (cur == NULL) { printf("未找到编号 %d 的饮品！\n", id); return; }

    /* 从链表摘下 */
    if (prev) prev->next = cur->next;
    else      menuHead = cur->next;

    /* 备份后释放，并刷新分类计数 */
    Drink backup = *cur;
    free(cur);
    refreshCategoryCounts();

    /* 入栈用于撤销（备份完整数据） */
    pushOp(OP_DEL_DRINK, &backup, NULL);

    printf("已删除：%s\n", backup.name);
}

/* 功能3：点单（创建订单并进入队列 + 操作入栈） */
void placeOrder() {
    if (menuHead == NULL) { printf("菜单为空，无法点单！\n"); return; }

    Order *od = (Order*)malloc(sizeof(Order));
    if (od == NULL) { printf("内存分配失败！\n"); return; }
    memset(od, 0, sizeof(Order));   /* 清零，避免 items 数组残留垃圾数据 */
    od->orderId = nextOrderId;
    od->itemCount = 0;
    od->total = 0;
    od->next = NULL;

    printf("请输入顾客姓名：");
    readLine(od->customer, MAX_NAME);

    displayMenu();
    printf("请选择饮品编号（输入 0 结束点单）：\n");
    while (od->itemCount < MAX_ITEMS) {
        int id, qty;
        printf("  饮品编号：");
        if (scanf("%d", &id) != 1) { while (getchar() != '\n'); printf("输入非法！\n"); continue; }
        if (id == 0) break;
        Drink *d = findDrinkById(id);
        if (d == NULL) { printf("  该编号不存在！\n"); continue; }
        printf("  数量：");
        if (scanf("%d", &qty) != 1 || qty <= 0) { printf("  数量非法！\n"); while (getchar() != '\n'); continue; }
        while (getchar() != '\n');

        /* 存入订单：若已点过同款则合并数量，否则新增一条 */
        int exist = -1;
        for (int k = 0; k < od->itemCount; k++) {
            if (od->items[k].drinkId == d->id) { exist = k; break; }
        }
        if (exist >= 0) {
            od->items[exist].quantity += qty;
            od->total += d->price * qty;
            printf("  已更新：%s x%d（¥%.2f）\n", d->name,
                   od->items[exist].quantity, d->price * od->items[exist].quantity);
        } else {
            OrderItem *it = &od->items[od->itemCount++];
            it->drinkId = d->id;
            strcpy(it->name, d->name);
            it->quantity = qty;
            it->price = d->price;
            od->total += d->price * qty;
            printf("  已添加：%s x%d（¥%.2f）\n", d->name, qty, d->price * qty);
        }
    }
    if (od->itemCount == 0) {
        printf("未选择任何饮品，订单取消。\n");
        free(od);
        return;
    }

    /* 入队列（队尾） */
    if (queueRear == NULL) queueFront = queueRear = od;
    else { queueRear->next = od; queueRear = od; }

    nextOrderId++;

    /* 入栈用于撤销（备份订单，注意 next 字段不备份语义） */
    Order ob = *od; ob.next = NULL;
    pushOp(OP_PLACE_ORDER, NULL, &ob);

    printf("\n订单 %d 已提交！顾客：%s  共 %d 种饮品  合计 ¥%.2f\n",
           od->orderId, od->customer, od->itemCount, od->total);
    printf("请等待出餐（先点先做）。\n\n");
}

/* 功能4：出餐（队列出队，先点先做，累加销量 + 操作入栈） */
void serveOrder() {
    if (queueFront == NULL) {
        printf("\n  当前没有待处理的订单！\n\n");
        return;
    }
    /* 出队 */
    Order *od = queueFront;
    queueFront = queueFront->next;
    if (queueFront == NULL) queueRear = NULL;

    /* 累加销量 */
    for (int i = 0; i < od->itemCount; i++) {
        Drink *d = findDrinkById(od->items[i].drinkId);
        if (d) d->sales += od->items[i].quantity;
    }
    refreshCategoryCounts();

    /* 备份订单用于撤销，并恢复 next 为 NULL */
    Order ob = *od; ob.next = NULL;
    pushOp(OP_SERVE_ORDER, NULL, &ob);

    printf("\n========== 出餐完成 ==========\n");
    printf("  订单号：%d\n", od->orderId);
    printf("  顾客：%s\n", od->customer);
    for (int i = 0; i < od->itemCount; i++) {
        printf("    %-18s x%d  ¥%.2f\n", od->items[i].name, od->items[i].quantity,
               od->items[i].price * od->items[i].quantity);
    }
    printf("  合计：¥%.2f\n", od->total);
    printf("==============================\n\n");

    free(od);
}

/* 功能5：撤销上一步操作（栈弹出，执行逆操作） */
void undoOperation() {
    Operation op;
    if (!popOp(&op)) {
        printf("\n  没有可撤销的操作了。\n\n");
        return;
    }
    switch (op.type) {
    case OP_ADD_DRINK: {
        /* 撤销"添加饮品" = 删除该饮品（不再入栈） */
        int id = op.drinkBackup.id;
        Drink *prev = NULL, *cur = menuHead;
        while (cur && cur->id != id) { prev = cur; cur = cur->next; }
        if (cur) {
            if (prev) prev->next = cur->next; else menuHead = cur->next;
            printf("撤销添加：已删除 %s\n", cur->name);
            free(cur);
            refreshCategoryCounts();
        }
        break;
    }
    case OP_DEL_DRINK: {
        /* 撤销"删除饮品" = 重新加回链表 */
        Drink *nd = (Drink*)malloc(sizeof(Drink));
        *nd = op.drinkBackup;
        nd->next = NULL;
        if (menuHead == NULL) menuHead = nd;
        else {
            Drink *t = menuHead;
            while (t->next) t = t->next;
            t->next = nd;
        }
        printf("撤销删除：已恢复 %s\n", nd->name);
        refreshCategoryCounts();
        break;
    }
    case OP_PLACE_ORDER: {
        /* 撤销"点单" = 从队列中移除该订单 */
        int oid = op.orderBackup.orderId;
        Order *prev = NULL, *cur = queueFront;
        while (cur && cur->orderId != oid) { prev = cur; cur = cur->next; }
        if (cur) {
            if (prev) prev->next = cur->next; else queueFront = cur->next;
            if (cur == queueRear) queueRear = prev;
            printf("撤销点单：已取消订单 %d\n", oid);
            free(cur);
        }
        break;
    }
    case OP_SERVE_ORDER: {
        /* 撤销"出餐" = 订单放回队首，并扣减已加的销量 */
        Order *nd = (Order*)malloc(sizeof(Order));
        *nd = op.orderBackup;
        nd->next = queueFront;
        queueFront = nd;
        if (queueRear == NULL) queueRear = nd;
        /* 扣减销量 */
        for (int i = 0; i < nd->itemCount; i++) {
            Drink *d = findDrinkById(nd->items[i].drinkId);
            if (d) d->sales -= nd->items[i].quantity;
        }
        refreshCategoryCounts();
        printf("撤销出餐：订单 %d 已放回队首\n", nd->orderId);
        break;
    }
    }
}

/* 功能6：查找饮品（按名字，顺序查找） */
void searchDrink() {
    char key[MAX_NAME];
    printf("请输入要查找的饮品名称（可输入部分关键字）：");
    readLine(key, MAX_NAME);
    if (strlen(key) == 0) { printf("关键字不能为空！\n"); return; }

    printf("\n========== 查找结果 ==========\n");
    int found = 0;
    Drink *d = menuHead;
    while (d) {
        if (strstr(d->name, key) != NULL) {
            printf("  %-4d %-18s %-8s ¥%-6.2f 销量:%d\n",
                   d->id, d->name, d->category, d->price, d->sales);
            found++;
        }
        d = d->next;
    }
    if (!found) printf("  未找到包含「%s」的饮品。\n", key);
    printf("==============================\n\n");
}

/* 功能7：销量排行榜（复制到数组 + 冒泡排序，按销量降序） */
void salesRanking() {
    /* 先统计菜单里有多少款饮品 */
    int n = 0;
    Drink *d = menuHead;
    while (d) { n++; d = d->next; }
    if (n == 0) { printf("\n  菜单为空，无法排行。\n\n"); return; }

    /* 复制到数组 */
    Drink **arr = (Drink**)malloc(n * sizeof(Drink*));
    d = menuHead;
    for (int i = 0; i < n; i++, d = d->next) arr[i] = d;

    /* 冒泡排序：按销量降序（销量相同按编号升序，保持稳定） */
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            int sj = arr[j]->sales, sk = arr[j+1]->sales;
            if (sj < sk || (sj == sk && arr[j]->id > arr[j+1]->id)) {
                Drink *t = arr[j]; arr[j] = arr[j+1]; arr[j+1] = t;
            }
        }
    }

    printf("\n========== 销量排行榜 ==========\n");
    printf("  %-4s %-6s %-18s %-8s %s\n", "名次", "编号", "名称", "分类", "销量");
    printf("  ------------------------------------------------\n");
    for (int i = 0; i < n; i++) {
        printf("  %-4d %-6d %-18s %-8s %d\n",
               i + 1, arr[i]->id, arr[i]->name, arr[i]->category, arr[i]->sales);
    }
    printf("================================\n\n");

    free(arr);
}

/* 功能8：按分类看菜单（分类树中序遍历） */
void viewByCategory() {
    if (catRoot == NULL) {
        printf("\n  还没有任何分类，请先添加饮品。\n\n");
        return;
    }
    refreshCategoryCounts();
    printf("\n========== 按分类查看菜单 ==========\n");
    inorderCategory(catRoot, printCategory);
    printf("\n===================================\n\n");
}

/* ============================ 五、初始化与清理 ============================ */

/* 初始化菜单：预置若干饮品 */
void initMenu() {
    struct { char name[MAX_NAME]; char cat[MAX_CAT]; float price; } init[] = {
        {"珍珠奶茶",   "奶茶", 12.0},
        {"芋泥波波奶茶","奶茶", 14.0},
        {"四季春茶",   "纯茶", 8.0},
        {"满杯西柚",   "果茶", 16.0},
        {"多肉葡萄",   "果茶", 18.0},
        {"拿铁咖啡",   "咖啡", 15.0},
        {"美式咖啡",   "咖啡", 12.0},                                                       
    };
    int cnt = sizeof(init) / sizeof(init[0]);
    for (int i = 0; i < cnt; i++) {
        Drink *nd = (Drink*)malloc(sizeof(Drink));
        nd->id = nextDrinkId++;
        strcpy(nd->name, init[i].name);
        strcpy(nd->category, init[i].cat);
        nd->price = init[i].price;
        nd->sales = 0;
        nd->next = NULL;
        /* 尾插 */
        if (menuHead == NULL) menuHead = nd;
        else {
            Drink *t = menuHead;
            while (t->next) t = t->next;
            t->next = nd;
        }
        /* 分类树 */
        catRoot = insertCategory(catRoot, init[i].cat);
    }
    refreshCategoryCounts();
}

/* 释放分类树 */
void freeCategoryTree(CategoryNode *root) {
    if (root == NULL) return;
    freeCategoryTree(root->left);
    freeCategoryTree(root->right);
    free(root);
}

/* 释放所有动态内存 */
void freeAll() {
    /* 菜单链表 */
    Drink *d = menuHead;
    while (d) { Drink *t = d->next; free(d); d = t; }
    menuHead = NULL;
    /* 订单队列 */
    Order *o = queueFront;
    while (o) { Order *t = o->next; free(o); o = t; }
    queueFront = queueRear = NULL;
    /* 操作栈 */
    Operation *op = opTop;
    while (op) { Operation *t = op->next; free(op); op = t; }
    opTop = NULL;
    /* 分类树 */
    freeCategoryTree(catRoot);
    catRoot = NULL;
}

/* ============================ 六、主菜单 ============================ */

void showMenu() {
    printf("\n********** 欢迎来到奶茶店点单系统 **********\n");
    printf("  1. 查看菜单        （链表遍历）\n");
    printf("  2. 添加/删除饮品   （链表增删）\n");
    printf("  3. 点单            （订单进队列）\n");
    printf("  4. 出餐            （队列出队，先点先做）\n");
    printf("  5. 撤销上一步操作  （栈）\n");
    printf("  6. 查找饮品        （按名字查）\n");
    printf("  7. 销量排行榜      （排序）\n");
    printf("  8. 按分类看菜单    （树遍历）\n");
    printf("  0. 退出\n");
    printf("********************************************\n");
    printf("请选择操作：");
}

int main() {
    int choice;
    initMenu();
    printf("系统已初始化，预置了 7 款饮品。\n");

    while (1) {
        showMenu();
        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            printf("输入非法，请重新选择！\n");
            continue;
        }
        while (getchar() != '\n');   /* 清除输入缓冲区 */

        switch (choice) {
        case 1: displayMenu();      break;
        case 2: {
            printf("  a. 添加饮品   b. 删除饮品\n请选择：");
            char c = getchar(); while (getchar() != '\n');
            if (c == 'a' || c == 'A') addDrink();
            else if (c == 'b' || c == 'B') deleteDrink();
            else printf("选择无效。\n");
            break;
        }
        case 3: placeOrder();       break;
        case 4: serveOrder();       break;
        case 5: undoOperation();    break;
        case 6: searchDrink();      break;
        case 7: salesRanking();     break;
        case 8: viewByCategory();   break;
        case 0:
            printf("感谢使用，再见！\n");
            freeAll();
            return 0;
        default:
            printf("无效的选择，请重新输入！\n");
        }
    }
    return 0;
}
