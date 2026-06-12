#pragma once

#include <iostream>
#include <fstream>
#include <cstdlib>

using namespace std;

template <typename T> class LinkList;	// 最外层：链表类（模板）提前声明

template <typename T> class Node		// 中间层：结点类（模板）
{
public:
    Node() : next(NULL) {}										// 默认的构造函数
    Node(const T& t) : data(t), next(NULL) {}					// 转换构造函数
    Node(const Node<T>& node) : data(node.data), next(NULL) {}	// 拷贝构造函数
    Node<T>& operator=(const Node<T>& node)					// 重载赋值运算符函数
    {
        data = node.data;				// 结点间赋值时，仅改变数据域，不改变链接方式
        return *this;
    }

    // 公共访问函数
    T& getData() { return data; }
    const T& getData() const { return data; }
    Node<T>* getNext() { return next; }
    const Node<T>* getNext() const { return next; }
    void setData(const T& t) { data = t; }
    void setNext(Node<T>* n) { next = n; }

private:
    T data;								// 最里层：数据域（形式数据类型）
    Node<T>* next;						// 指针域
    friend class LinkList<T>;			// 声明友类，以使LinkList<T>类的成员函数访问结点类的私有成员data和next
};

template <typename T> class LinkList			// 单向链表类模板设计
{
public:
    LinkList(int n = 0, const T* array = NULL);		// 构造函数
    LinkList(const LinkList& list);				// (深)拷贝构造函数
    ~LinkList();								// 析构函数
    LinkList& operator=(const LinkList& list);	// (深)赋值运算符函数

    void PutList(ostream& out) const;			// 输出链表所有结点的数据
    void GetList(istream& in);					// 从输入设备in获取数据，形成链表
    int Save(const char* filename);				// 将链表所有结点的数据写入指定文件
    int Load(const char* filename);				// 从指定文件中读取数据，构造链表
    void ShowList() const;						// 输出链表所有结点的数据

    Node<T>* Insert(const T& t);				// 插入一个结点成为新的首结点
    Node<T>* InsertBefore(const T& t);			// 在当前结点之前插入一个结点
    Node<T>* InsertAfter(const T& t);			// 在当前结点之后插入一个结点
    Node<T>* Append(const T& t);				// 追加一个结点成为新的尾结点

    void FreeList();							// 释放链表中的所有结点
    T DeleteCurNode() throw(int);				// 删除当前结点
    T ModifyData(const T& t) throw(int);		// 修改(替换)当前结点的数据域数值
    int NumNodes() const;						// 返回结点数
    int CurPos() const;							// 返回当前结点的序号
    Node<T>* CurNode();							// 返回当前结点的地址
    T& CurData() throw(int);					// 引用返回当前结点数据域成员

    Node<T>* GoTop(), * Go(int n), * GoBottom();	// 当前结点绝对定位
    Node<T>* Skip(int n = 1)  throw(int);			// 当前结点相对定位

    // 排序函数，使用比较函数
    template<typename Compare>
    void Sort(Compare comp);

    void Reverse();								// 链表结点倒置
    bool contains(const T& target) const;
    Node<T>* getNode(int index) const;

private:
    Node<T>* head, * cur_node;	// 链表首结点地址、当前结点地址
    int num;					// 用于记录链表中结点的个数
};

/********************************************************************
 * 类模板成员函数实现
 ********************************************************************/

template<typename T>
Node<T>* LinkList<T>::getNode(int index) const {
    Node<T>* p = head;
    int i = 0;

    while (p != nullptr && i < index) {
        p = p->getNext();
        i++;
    }
    return p;
}

template<typename T>
bool LinkList<T>::contains(const T& target) const {
    Node<T>* p = head;
    while (p) {
        if (p->getData() == target) return true;
        p = p->getNext();
    }
    return false;
}

template <typename T>
LinkList<T>::LinkList(int n, const T* array) : head(NULL), cur_node(NULL), num(0)
{
    Node<T>* p;
    for (int i = n - 1; i >= 0; i--)
    {
        p = new Node<T>;
        if (array != NULL)
            p->setData(array[i]);
        p->setNext(head);
        head = p;
    }
    cur_node = head;
    num = n;
}

template <typename T>
LinkList<T>::LinkList(const LinkList& list) : head(NULL), cur_node(NULL), num(0)
{
    *this = list;
}

template <typename T>
LinkList<T>::~LinkList()
{
    FreeList();
}

template <typename T>
LinkList<T>& LinkList<T>::operator=(const LinkList& list)
{
    if (this == &list)
        return *this;
    FreeList();
    Node<T>* temp = NULL;
    for (Node<T>* p = list.head; p != NULL; p = p->getNext())
    {
        Append(p->getData());
        if (p == list.cur_node)
            temp = cur_node;
    }
    cur_node = temp;
    return *this;
}

template <typename T>
void LinkList<T>::PutList(ostream& out) const
{
    int i = 1;
    out << '(' << num << ')' << endl;
    for (Node<T>* p = head; p != NULL; p = p->getNext()) {
        out << i << ". ";
        out << p->getData() << endl;
        i++;
    }
}

template <typename T>
void LinkList<T>::GetList(istream& in)
{
    T x;
    char str[80];
    int n;
    in.getline(str, 80, '(');
    in.getline(str, 80);
    n = atoi(str);
    for (int i = 0; i < n; i++)
    {
        in >> x;
        Append(x);
    }
    cur_node = head;
    in.clear();
    in.sync();
}

template <typename T>
ostream& operator<<(ostream& out, const LinkList<T>& list)
{
    list.PutList(out);
    return out;
}

template <typename T>
istream& operator>>(istream& in, LinkList<T>& list)
{
    list.GetList(in);
    return in;
}

template <typename T>
int LinkList<T>::Save(const char* filename)
{
    ofstream outfile(filename);
    if (outfile.fail())
        return 0;
    outfile << *this;
    outfile.close();
    return num;
}

template <typename T>
int LinkList<T>::Load(const char* filename)
{
    int n = NumNodes();
    ifstream infile(filename);
    if (infile.fail())
        return 0;
    infile >> *this;
    infile.close();
    cur_node = head;
    return num - n;
}

template <typename T>
void LinkList<T>::ShowList() const
{
    cout << "head";
    for (Node<T>* p = head; p != NULL; p = p->getNext())
        cout << (p == cur_node ? " ->*" : " -> ") << p->getData();
    cout << " -> NULL" << endl;
}

template <typename T>
Node<T>* LinkList<T>::Insert(const T& t)
{
    Node<T>* p = new Node<T>(t);
    p->setNext(head);
    head = p;
    num++;
    return cur_node = p;
}

template <typename T>
Node<T>* LinkList<T>::InsertBefore(const T& t)
{
    if (cur_node == NULL || head == NULL)
        return cur_node = NULL;
    Node<T>* p = new Node<T>(t);
    if (cur_node == head)
    {
        p->setNext(head);
        head = p;
    }
    else
    {
        Skip(-1);
        p->setNext(cur_node->getNext());
        cur_node->setNext(p);
    }
    num++;
    return cur_node = p;
}

template <typename T>
Node<T>* LinkList<T>::InsertAfter(const T& t)
{
    if (cur_node == NULL || head == NULL)
        return cur_node = NULL;
    Node<T>* p = new Node<T>(t);
    p->setNext(cur_node->getNext());
    cur_node->setNext(p);
    num++;
    return cur_node = p;
}

template <typename T>
Node<T>* LinkList<T>::Append(const T& t)
{
    Node<T>* p = new Node<T>(t);
    if (head == NULL)
        head = p;
    else
    {
        for (cur_node = head; cur_node->getNext() != NULL; cur_node = cur_node->getNext())
            ;
        cur_node->setNext(p);
    }
    num++;
    return cur_node = p;
}

template <typename T>
void LinkList<T>::FreeList()
{
    Node<T>* p;
    while (head != NULL)
    {
        p = head;
        head = head->getNext();
        delete p;
    }
    cur_node = NULL;
    num = 0;
}

template <typename T>
T LinkList<T>::DeleteCurNode() throw(int)
{
    if (cur_node == NULL || head == NULL)
        throw - 1;
    Node<T>* p;
    T x;
    if (cur_node == head)
    {
        p = head;
        head = head->getNext();
        x = p->getData();
        delete p;
        cur_node = head;
    }
    else
    {
        Skip(-1);
        p = cur_node->getNext();
        cur_node->setNext(p->getNext());
        cur_node = p->getNext();
        x = p->getData();
        delete p;
    }
    num--;
    return x;
}

template <typename T>
T LinkList<T>::ModifyData(const T& t) throw(int)
{
    if (cur_node == NULL)
        throw - 1;
    T x = cur_node->getData();
    cur_node->setData(t);
    return x;
}

template <typename T>
int LinkList<T>::NumNodes() const
{
    return num;
}

template <typename T>
int LinkList<T>::CurPos() const
{
    if (cur_node == NULL)
        return -1;
    int n = 0;
    Node<T>* p;
    for (p = head; p != NULL && p != cur_node; p = p->getNext(), n++)
        ;
    if (p == NULL)
        return -1;
    return n;
}

template <typename T>
Node<T>* LinkList<T>::CurNode()
{
    return cur_node;
}

template <typename T>
T& LinkList<T>::CurData() throw(int)
{
    if (cur_node != NULL)
        return cur_node->getData();
    else
        throw - 1;
}

template <typename T>
Node<T>* LinkList<T>::GoTop()
{
    return cur_node = head;
}

template <typename T>
Node<T>* LinkList<T>::Go(int n)
{
    if (n<0 || n>num)
        return cur_node = NULL;
    int i = 0;
    cur_node = head;
    while (cur_node != NULL && i < n)
    {
        cur_node = cur_node->getNext();
        i++;
    }
    return cur_node;
}

template <typename T>
Node<T>* LinkList<T>::GoBottom()
{
    if (head == NULL)
        cur_node = NULL;
    for (cur_node = head; cur_node->getNext() != NULL; cur_node = cur_node->getNext())
        ;
    return cur_node;
}

template <typename T>
Node<T>* LinkList<T>::Skip(int n) throw(int)
{
    if (cur_node == NULL)
        throw - 1;
    int m = CurPos() + n;
    return cur_node = Go(m);
}

// 排序函数实现
template <typename T>
template <typename Compare>
void LinkList<T>::Sort(Compare comp)
{
    if (head == NULL || head->getNext() == NULL) return;
    Node<T>* p, * pGuard, * rest;
    // 首先将原链表拆成两条链表
    rest = head->getNext();          // 旧链：原第一个结点起
    head->setNext(NULL);             // 新链：单结点链表，原第 0 个结点
    // 依次处理，直至旧链为空
    while (rest != NULL)
    {
        p = rest;
        rest = rest->getNext();      // 卸下旧链"首"结点
        if (comp(p->getData(), head->getData()))
        {
            p->setNext(head);
            head = p;
            continue;
        }
        pGuard = head;
        while (pGuard->getNext() != NULL && !comp(p->getData(), pGuard->getNext()->getData()))
            pGuard = pGuard->getNext();
        p->setNext(pGuard->getNext());
        pGuard->setNext(p);
    }
}

template <typename T>
void LinkList<T>::Reverse()
{
    if (head == NULL || head->getNext() == NULL)
        return;
    Node<T>* p, * rest = head->getNext();
    head->setNext(NULL);
    while (rest != NULL)
    {
        p = rest;
        rest = rest->getNext();
        p->setNext(head);
        head = p;
    }
}
