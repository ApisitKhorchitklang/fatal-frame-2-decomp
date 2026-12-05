#include "zero2.h"

extern "C" {
void *memcpy(void *dst, const void *src, unsigned int n);
}

struct _SLL_CELL
{
    _SLL_CELL *next;
    int pad[3];
};

struct SINGLE_LINK_LIST
{
    unsigned int size;
    int num;
    _SLL_CELL *head;
    _SLL_CELL *tail;
};

void *EFFECT_MALLOC(int size);
void EFFECT_FREE(void *p);

void SingleLinkListInit(SINGLE_LINK_LIST *list, unsigned int size);
int SingleLinkListRemoveBegin(SINGLE_LINK_LIST *list);
void *SingleLinkListCellBodyPtr(const _SLL_CELL *cell);

static inline int SingleLinkListGetNum(const SINGLE_LINK_LIST *list)
{
    if (list == 0)
    {
        return 0;
    }
    return list->num;
}

_SLL_CELL *SingleLinkListCellAlloc(const SINGLE_LINK_LIST *list)
{
    _SLL_CELL *cell = (_SLL_CELL *)EFFECT_MALLOC(list->size + sizeof(_SLL_CELL));

    if (cell)
    {
        cell->next = 0;
    }
    return cell;
}

void SingleLinkListCellFree(_SLL_CELL *cell)
{
    if (cell)
    {
        EFFECT_FREE(cell);
    }
}

SINGLE_LINK_LIST *SingleLinkListAlloc(unsigned int size)
{
    SINGLE_LINK_LIST *list = 0;

    if (size)
    {
        list = (SINGLE_LINK_LIST *)EFFECT_MALLOC(sizeof(SINGLE_LINK_LIST));
        if (list)
        {
            SingleLinkListInit(list, size);
        }
    }
    return list;
}

void SingleLinkListInit(SINGLE_LINK_LIST *list, unsigned int size)
{
    if (list)
    {
        list->size = size;
        list->num = 0;
        list->tail = 0;
        list->head = 0;
    }
}

void SingleLinkListFree(SINGLE_LINK_LIST *list)
{
    if (list)
    {
        while (SingleLinkListGetNum(list))
        {
            SingleLinkListRemoveBegin(list);
        }
        EFFECT_FREE(list);
    }
}

void SingleLinkListAllCellFree(SINGLE_LINK_LIST *list)
{
    if (list)
    {
        while (SingleLinkListGetNum(list))
        {
            SingleLinkListRemoveBegin(list);
        }
        list->num = 0;
    }
}

_SLL_CELL *SingleLinkListAddEnd(SINGLE_LINK_LIST *list, const void *body)
{
    _SLL_CELL *ret = 0;

    if (list)
    {
        _SLL_CELL *cell = SingleLinkListCellAlloc(list);

        if (cell)
        {
            memcpy(SingleLinkListCellBodyPtr(cell), body, list->size);
            if (list->tail)
            {
                list->tail->next = cell;
            }
            else
            {
                list->head = cell;
            }
            list->tail = cell;
            list->num++;
            ret = cell;
        }
    }
    return ret;
}

int SingleLinkListRemoveBegin(SINGLE_LINK_LIST *list)
{
    int ret = 0;
    _SLL_CELL *cell;

    if (SingleLinkListGetNum(list))
    {
        cell = list->head;
        list->head = cell->next;
        SingleLinkListCellFree(cell);
        ret = 1;
        list->num--;
        if (list->num == 0)
        {
            list->tail = 0;
        }
    }
    return ret;
}

int SingleLinkListRemove(SINGLE_LINK_LIST *list, _SLL_CELL *cell)
{
    int ret = 0;
    _SLL_CELL *prev;

    if (SingleLinkListGetNum(list))
    {
        if (list->head == cell)
        {
            ret = SingleLinkListRemoveBegin(list);
        }
        else
        {
            _SLL_CELL *next;

            prev = list->head;
            while ((next = prev->next) != 0)
            {
                if (next == cell)
                {
                    prev->next = cell->next;
                    if (list->tail == cell)
                    {
                        list->tail = prev;
                    }
                    SingleLinkListCellFree(cell);
                    ret = 1;
                    list->num--;
                    break;
                }
                prev = next;
            }
        }
    }
    return ret;
}

void *SingleLinkListCellBodyPtr(const _SLL_CELL *cell)
{
    return (void *)(cell + 1);
}
