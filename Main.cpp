/*
 * @author: YuZhangWang
 * @date: 2022-06-18 12:10:03
 * @link: https://yuzhang.wang/
 */

#include <iostream>
#include <stdlib.h>

using namespace std;

typedef struct ListNode
{
    char Data;
    ListNode* Next;
} ListNode;

class Stack
{
    ListNode* Top;

public:
    Stack();

    ~Stack();

    void Push(char E);

    void Pop();

    int Emptystack();

    void Pair(char* St);
};

Stack::Stack()
{
    Top = NULL;
}

Stack::~Stack()
{
    ListNode* P = new ListNode;
    while (Top)
    {
        P = Top->Next;
        delete Top;
        Top = P;
    }
}

void Stack::Push(char E)
{
    ListNode* S = new ListNode;
    if (!S)
    {
        cout << "内存分配失败";
        return;
    }
    S->Data = E;
    S->Next = Top;
    Top = S;
}

void Stack::Pop()
{
    if (Top == NULL)
    {
        cout << "溢出";
        return;
    }

    ListNode* P = new ListNode;
    char X = '0';
    X = Top->Data;
    P = Top;
    Top = Top->Next;
    delete P;
}

int Stack::Emptystack()
{
    if (Top == NULL)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}

void Stack::Pair(char* St)
{
    while (*St)
    {
        if (*St == '(' || *St == '[' || *St == '{')
        {
            Push(*St);
            St++;
        }
        else if (*St == ')' || *St == ']' || *St == '}')
        {
            if (Emptystack())
            {
                cout << "括号不匹配" << endl;
                return;
            }
            else if (*St == ')')
            {
                if (Top->Data == '(')
                {
                    Pop();
                    St++;
                }
                else
                {
                    cout << "括号不匹配" << endl;
                    return;
                }
            }
            else if (*St == ']')
            {
                if (Top->Data == '[')
                {
                    Pop();
                    St++;
                }
                else
                {
                    cout << "括号不匹配" << endl;
                    return;
                }
            }
            else if (*St == '}')
            {
                if (Top->Data == '{')
                {
                    Pop();
                    St++;
                }
                else
                {
                    cout << "括号不匹配" << endl;
                    return;
                }
            }
        }
        else
        {
            cout << "字符串中带有非法规定输入" << endl;
            return;
        }
    }

    if (Emptystack())
    {
        cout << "括号匹配" << endl;
    }
    else
    {
        cout << "括号不匹配" << endl;
        return;
    }
}

int main()
{
    char* St = new char[256];

    while (1)
    {
        char M;
        while (1)
        {
            cout << "请输入一串只有英文括号的字符串:" << endl;
            cin >> St;
            if (St[0] == '(' || St[0] == '[' || St[0] == '{')
            {
                break;
            }
            else if (St[0] == ')' || St[0] == ']' || St[0] == '}')
            {
                cout << "括号不匹配" << endl;
            }
            else
            {
                continue;
            }
        }
        Stack S;
        S.Pair(St);
        S.~Stack();
        cout << "是否继续进行匹配？请输入Y或N:" << endl;
        cin >> M;
        if (M == 'N' || M == 'n')
        {
            break;
        }
    }
    return 0;
}