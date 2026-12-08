#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LEN 100
#define MAX_ARTIST_LEN 100
#define MAX_ALBUM_LEN 100

typedef struct {
    char name[50];
    char artist[50];
    char album[50];
} Song;

typedef struct ListNode {
    Song song;
    struct ListNode* next;
} ListNode;

typedef struct QueueNode {
    Song song;
    struct QueueNode* next;
} QueueNode;

typedef struct {
    QueueNode* front;
    QueueNode* rear;
    int size;
} Queue;

typedef struct StackNode {
    Song song;
    struct StackNode* next;
} StackNode;

typedef struct {
    StackNode* top;
    int size;
} Stack;

ListNode* createListNode(Song song) {
    ListNode* node = (ListNode*)malloc(sizeof(ListNode));
    if (node == NULL) {
        printf("Memory allocation failed\n");
        return NULL;
    }
    node->song = song;
    node->next = NULL;
    return node;
}

void addSongToList(ListNode** head, Song song) {
    ListNode* newNode = createListNode(song);
    if (newNode == NULL) return;

    if (*head == NULL) {
        *head = newNode;
    } else {
        ListNode* current = *head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = newNode;
    }
    printf("歌曲 \"%s\" 添加成功！\n", song.name);
}

ListNode* findSongInList(ListNode* head, char* name) {
    ListNode* current = head;
    while (current != NULL) {
        if (strcmp(current->song.name, name) == 0) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

int deleteSongFromList(ListNode** head, char* name) {
    ListNode *current, *prev;
    if (*head == NULL) {
        printf("Song List is Empty ！\n");
        return 0;
    }

    current = *head;
    prev = NULL;
    if (strcmp(current->song.name, name) == 0) {
        *head = current->next;
        free(current);
        printf("Song \"%s\" Delete Sucess！\n", name);
        return 1;
    }

    while (current != NULL && strcmp(current->song.name, name) != 0) {
        prev = current;
        current = current->next;
    }
    if (current == NULL) {
        printf("未找到歌曲 \"%s\"！\n", name);
        return 0;
    }

    prev->next = current->next;
    free(current);
    printf("歌曲 \"%s\" 删除成功！\n", name);
    return 1;
}

void displayAllSongs(ListNode* head) {
    ListNode* current;
    int index;
    if (head == NULL) {
        printf("歌曲列表为空！\n");
        return;
    }

    printf("\n========== 歌曲列表 ==========\n");
    printf("%-4s %-30s %-20s %-30s\n", "序号", "歌曲名称", "歌手", "专辑");
    printf("------------------------------------------------------------\n");

    index = 1;
    current = head;
    while (current != NULL) {
        printf("%-4d %-30s %-20s %-30s\n",
               index++,
               current->song.name,
               current->song.artist,
               current->song.album);
        current = current->next;
    }
    printf("================================\n\n");
}

int modifySongInList(ListNode* head, char* name) {
    ListNode* node = findSongInList(head, name);
    char newName[MAX_NAME_LEN];
    char newArtist[MAX_ARTIST_LEN];
    char newAlbum[MAX_ALBUM_LEN];
    if (node == NULL) {
        printf("未找到歌曲 \"%s\"！\n", name);
        return 0;
    }

    printf("当前歌曲信息：\n");
    printf("  名称：%s\n", node->song.name);
    printf("  歌手：%s\n", node->song.artist);
    printf("  专辑：%s\n", node->song.album);
    printf("\n请输入新的信息：\n");

    printf("新名称（直接回车保持原值）：");
    fgets(newName, MAX_NAME_LEN, stdin);
    newName[strcspn(newName, "\n")] = 0;
    if (strlen(newName) > 0) {
        strcpy(node->song.name, newName);
    }

    printf("新歌手（直接回车保持原值）：");
    fgets(newArtist, MAX_ARTIST_LEN, stdin);
    newArtist[strcspn(newArtist, "\n")] = 0;
    if (strlen(newArtist) > 0) {
        strcpy(node->song.artist, newArtist);
    }

    printf("新专辑（直接回车保持原值）：");
    fgets(newAlbum, MAX_ALBUM_LEN, stdin);
    newAlbum[strcspn(newAlbum, "\n")] = 0;
    if (strlen(newAlbum) > 0) {
        strcpy(node->song.album, newAlbum);
    }

    printf("修改成功！\n");
    return 1;
}

void sortSongsByName(ListNode** head) {
    int swapped;
    ListNode *ptr1, *lptr;
    Song temp;
    if (*head == NULL || (*head)->next == NULL) {
        return;
    }

    do {
        swapped = 0;
        ptr1 = *head;
        lptr = NULL;
        while (ptr1->next != lptr) {
            if (strcmp(ptr1->song.name, ptr1->next->song.name) > 0) {
                temp = ptr1->song;
                ptr1->song = ptr1->next->song;
                ptr1->next->song = temp;
                swapped = 1;
            }
            ptr1 = ptr1->next;
        }
        lptr = ptr1;
    } while (swapped);
    printf("歌曲列表已按名称排序！\n");
}

void initQueue(Queue* queue) {
    queue->front = NULL;
    queue->rear = NULL;
    queue->size = 0;
}

void enqueue(Queue* queue, Song song) {
    QueueNode* newNode = (QueueNode*)malloc(sizeof(QueueNode));
    if (newNode == NULL) {
        printf("内存分配失败！\n");
        return;
    }
    newNode->song = song;
    newNode->next = NULL;

    if (queue->rear == NULL) {
        queue->front = queue->rear = newNode;
    } else {
        queue->rear->next = newNode;
        queue->rear = newNode;
    }
    queue->size++;
    printf("歌曲 \"%s\" 已添加到播放队列！\n", song.name);
}

int dequeue(Queue* queue, Song* song) {
    QueueNode* temp;
    if (queue->front == NULL) {
        printf("播放队列为空！\n");
        return 0;
    }
    temp = queue->front;
    *song = temp->song;
    queue->front = queue->front->next;
    if (queue->front == NULL) {
        queue->rear = NULL;
    }
    free(temp);
    queue->size--;
    return 1;
}

void displayQueue(Queue* queue) {
    QueueNode* current;
    int index;
    if (queue->front == NULL) {
        printf("播放队列为空！\n");
        return;
    }
    printf("\n========== 播放队列 ==========\n");
    printf("%-4s %-30s %-20s %-30s\n", "序号", "歌曲名称", "歌手", "专辑");
    printf("------------------------------------------------------------\n");

    index = 1;
    current = queue->front;
    while (current != NULL) {
        printf("%-4d %-30s %-20s %-30s\n",
               index++,
               current->song.name,
               current->song.artist,
               current->song.album);
        current = current->next;
    }
    printf("================================\n");
    printf("队列中共有 %d 首歌曲\n\n", queue->size);
}

void clearQueue(Queue* queue) {
    QueueNode* temp;
    while (queue->front != NULL) {
        temp = queue->front;
        queue->front = queue->front->next;
        free(temp);
    }
    queue->rear = NULL;
    queue->size = 0;
}

void initStack(Stack* stack) {
    stack->top = NULL;
    stack->size = 0;
}

void push(Stack* stack, Song song) {
    StackNode* newNode = (StackNode*)malloc(sizeof(StackNode));
    if (newNode == NULL) {
        printf("内存分配失败！\n");
        return;
    }
    newNode->song = song;
    newNode->next = stack->top;
    stack->top = newNode;
    stack->size++;
}

int pop(Stack* stack, Song* song) {
    StackNode* temp;
    if (stack->top == NULL) {
        printf("播放历史为空！\n");
        return 0;
    }
    temp = stack->top;
    *song = temp->song;
    stack->top = stack->top->next;
    free(temp);
    stack->size--;
    return 1;
}

void displayStack(Stack* stack) {
    StackNode* current;
    int index;
    if (stack->top == NULL) {
        printf("播放历史为空！\n");
        return;
    }
    printf("\n========== 播放历史 ==========\n");
    printf("%-4s %-30s %-20s %-30s\n", "序号", "歌曲名称", "歌手", "专辑");
    printf("------------------------------------------------------------\n");

    index = 1;
    current = stack->top;
    while (current != NULL) {
        printf("%-4d %-30s %-20s %-30s\n",
               index++,
               current->song.name,
               current->song.artist,
               current->song.album);
        current = current->next;
    }
    printf("================================\n");
    printf("历史记录中共有 %d 首歌曲\n\n", stack->size);
}

void clearStack(Stack* stack) {
    StackNode* temp;
    while (stack->top != NULL) {
        temp = stack->top;
        stack->top = stack->top->next;
        free(temp);
    }
    stack->size = 0;
}

Song inputSong() {
    Song song;
    printf("请输入歌曲名称：");
    fgets(song.name, MAX_NAME_LEN, stdin);
    song.name[strcspn(song.name, "\n")] = 0;

    printf("请输入歌手：");
    fgets(song.artist, MAX_ARTIST_LEN, stdin);
    song.artist[strcspn(song.artist, "\n")] = 0;

    printf("请输入专辑：");
    fgets(song.album, MAX_ALBUM_LEN, stdin);
    song.album[strcspn(song.album, "\n")] = 0;
    return song;
}

int getListLength(ListNode* head) {
    int count = 0;
    ListNode* current = head;
    while (current != NULL) {
        count++;
        current = current->next;
    }
    return count;
}

void shuffleQueue(Queue* queue) {
    int size, i, j;
    Song* songs;
    QueueNode* current;
    Song temp;
    if (queue->front == NULL || queue->size <= 1) {
        printf("播放队列为空或只有一首歌曲，无需打乱！\n");
        return;
    }

    size = queue->size;
    songs = (Song*)malloc(size * sizeof(Song));
    if (songs == NULL) {
        printf("内存分配失败！\n");
        return;
    }

    current = queue->front;
    for (i = 0; i < size; i++) {
        songs[i] = current->song;
        current = current->next;
    }

    for (i = size - 1; i > 0; i--) {
        j = rand() % (i + 1);
        temp = songs[i];
        songs[i] = songs[j];
        songs[j] = temp;
    }

    clearQueue(queue);
    for (i = 0; i < size; i++) {
        QueueNode* newNode = (QueueNode*)malloc(sizeof(QueueNode));
        if (newNode == NULL) {
            printf("内存分配失败！\n");
            free(songs);
            return;
        }
        newNode->song = songs[i];
        newNode->next = NULL;
        if (queue->rear == NULL) {
            queue->front = queue->rear = newNode;
        } else {
            queue->rear->next = newNode;
            queue->rear = newNode;
        }
        queue->size++;
    }
    free(songs);
    printf("播放队列已随机打乱！\n");
}

void showMainMenu() {
    printf("\n========== 音乐播放器 ==========\n");
    printf("1. 歌曲管理\n");
    printf("2. 播放队列管理\n");
    printf("3. 播放历史查看\n");
    printf("4. 播放歌曲（从队列中播放）\n");
    printf("5. 随机打乱播放队列\n");
    printf("0. 退出程序\n");
    printf("================================\n");
    printf("请选择操作：");
}

void showSongMenu() {
    printf("\n========== 歌曲管理 ==========\n");
    printf("1. 添加歌曲\n");
    printf("2. 删除歌曲\n");
    printf("3. 修改歌曲\n");
    printf("4. 查询歌曲\n");
    printf("5. 显示所有歌曲\n");
    printf("6. 按名称排序\n");
    printf("0. 返回主菜单\n");
    printf("================================\n");
    printf("请选择操作：");
}

void showQueueMenu() {
    printf("\n========== 播放队列管理 ==========\n");
    printf("1. 添加歌曲到播放队列\n");
    printf("2. 显示播放队列\n");
    printf("3. 清空播放队列\n");
    printf("4. 随机打乱播放队列\n");
    printf("0. 返回主菜单\n");
    printf("================================\n");
    printf("请选择操作：");
}

int main()
{
    ListNode *songList = NULL;
    Queue playQueue;
    Stack playHistory;
    int choice, subChoice;
    char name[MAX_NAME_LEN];
    Song song;

    initQueue(&playQueue);
    initStack(&playHistory);
    srand((unsigned int)time(NULL));

    printf("欢迎使用音乐播放器！\n");
    while (1)
    {
        showMainMenu();
        scanf("%d", &choice);
        getchar();

        switch (choice)
        {
        case 1:
            while (1)
            {
                showSongMenu();
                scanf("%d", &subChoice);
                getchar();
                switch (subChoice)
                {
                case 1:
                    song = inputSong();
                    addSongToList(&songList, song);
                    break;
                case 2:
                    printf("请输入要删除的歌曲名称：");
                    fgets(name, MAX_NAME_LEN, stdin);
                    name[strcspn(name, "\n")] = 0;
                    deleteSongFromList(&songList, name);
                    break;
                case 3:
                    printf("请输入要修改的歌曲名称：");
                    fgets(name, MAX_NAME_LEN, stdin);
                    name[strcspn(name, "\n")] = 0;
                    modifySongInList(songList, name);
                    break;
                case 4:
                    printf("请输入要查询的歌曲名称：");
                    fgets(name, MAX_NAME_LEN, stdin);
                    name[strcspn(name, "\n")] = 0;
                    {
                        ListNode *found = findSongInList(songList, name);
                        if (found != NULL)
                        {
                            printf("\n找到歌曲：\n");
                            printf("  名称：%s\n", found->song.name);
                            printf("  歌手：%s\n", found->song.artist);
                            printf("  专辑：%s\n", found->song.album);
                        }
                        else
                        {
                            printf("未找到歌曲 \"%s\"！\n", name);
                        }
                    }
                    break;
                case 5:
                    displayAllSongs(songList);
                    break;
                case 6:
                    sortSongsByName(&songList);
                    break;
                case 0:
                    goto main_menu;
                default:
                    printf("无效的选择，请重新输入！\n");
                }
            }
        main_menu:
            break;
        case 2:
            while (1)
            {
                showQueueMenu();
                scanf("%d", &subChoice);
                getchar();
                switch (subChoice)
                {
                case 1:
                    printf("请输入要添加到播放队列的歌曲名称：");
                    fgets(name, MAX_NAME_LEN, stdin);
                    name[strcspn(name, "\n")] = 0;
                    {
                        ListNode *found = findSongInList(songList, name);
                        if (found != NULL)
                        {
                            enqueue(&playQueue, found->song);
                        }
                        else
                        {
                            printf("未找到歌曲 \"%s\"！请先在歌曲管理中添加该歌曲。\n", name);
                        }
                    }
                    break;
                case 2:
                    displayQueue(&playQueue);
                    break;
                case 3:
                    clearQueue(&playQueue);
                    printf("播放队列已清空！\n");
                    break;
                case 4:
                    shuffleQueue(&playQueue);
                    break;
                case 0:
                    goto main_menu2;
                default:
                    printf("无效的选择，请重新输入！\n");
                }
            }
        main_menu2:
            break;
        case 3:
            displayStack(&playHistory);
            break;
        case 4:
            if (dequeue(&playQueue, &song))
            {
                printf("\n正在播放：\n");
                printf("  名称：%s\n", song.name);
                printf("  歌手：%s\n", song.artist);
                printf("  专辑：%s\n", song.album);
                printf("播放完成！\n");
                push(&playHistory, song);
            }
            break;
        case 5:
            shuffleQueue(&playQueue);
            break;
        case 0:
            printf("感谢使用，再见！\n");
            while (songList != NULL)
            {
                ListNode *temp = songList;
                songList = songList->next;
                free(temp);
            }
            clearQueue(&playQueue);
            clearStack(&playHistory);
            system("pause");
            return 0;
        default:
            printf("无效的选择，请重新输入！\n");
        }
    }
    return 0;
}

