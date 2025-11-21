#include <bits/stdc++.h>
using namespace std;
int main()
{
    return 0;
}

/*template<class Elem>
class List{
public:
    virtual void clear();
    virtual bool push_back(const Elem&);
    //virtual bool remove(Elem&);
    virtual void setStart();
    virtual void setEnd();
    virtual bool empty();
    virtual void print() const;
};*/

template <class Elem>
class SeqList
{
private:
    int maxsize = 4;
    int listsize = 0;
    Elem *head = nullptr;
    bool doubleM()
    {
        Elem *temp = new Elem[maxsize * 2];
        if (!temp)
        {
            return false;
        }
        maxsize *= 2;
        for (int i = 0; i < listsize; i++)
        {
            temp[i] = head[i];
        }
        delete[] head;
        head = temp;
        return true;
    }

public:
    SeqList()
    {
        head = new Elem[4];
    }
    ~SeqList()
    {
        delete[] head;
    }
    void clear()
    {
        listsize = 0;
    }
    bool push_back(const Elem &arr)
    {
        if (listsize >= maxsize)
        {
            if (!doubleM())
            {
                return false;
            }
        }
        head[listsize++] = arr;
    }
    bool empty()
    {
        if (listsize == 0)
            return true;
        else
            return false;
    }
    void print() const
    {
        for (int i = 0; i < listsize; i++)
        {
            cout << head[i] << endl;
        }
    }
};

template <class Elem>
class LinkListNode
{
public:
    Elem element;
    LinkListNode *next;
    LinkListNode(const Elem &temp = Elem(), LinkListNode *tempptr = nullptr)
    {
        element = temp;
        next = tempptr;
    }
};

template <class Elem>
class LinkList
{
private:
    LinkListNode<Elem> *head, *tail, *curr;
    void initialize()
    {
        head = tail = curr = new LinkListNode<Elem>;
    }
    void del()
    {
        while (head)
        {
            curr = head;
            head = head->next;
            delete curr;
        }
    }

public:
    LinkList()
    {
        initialize();
    }
    ~LinkList()
    {
        del();
    }
    void assign(int n)
    {
        for (int i = 1; i <= n; i++)
        {
            tail->next = new LinkListNode<Elem>;
            tail = tail->next;
        }
    }
    void getvalue(Elem &x)
    {
        x = curr->element;
    }
    LinkListNode<Elem> *find(Elem x)
    {
        auto *tptr = head;
        while (tptr->element != x)
        {
            tptr = tptr->next;
            if (!tptr)
                break;
        }
        return tptr;
    }
    bool empty()
    {
        if (!head->next)
            return true;
        else
            return false;
    }
    void prev()
    {
        auto *tptr = head;
        while (tptr->next != curr)
        {
            tptr = tptr->next;
        }
        curr = tptr;
    }
    void next()
    {
        curr = curr->next;
    }
    bool insert(Elem x)
    {
        auto *tptr = new LinkListNode<Elem>(x);
        if (!tptr)
        {
            return false;
        }
        tptr->next = curr->next;
        curr->next = tptr;
        if (tail->next)
        {
            tail = tail->next;
        }
        return true;
    }
    bool remove(Elem &x)
    {
        auto *tptr = curr->next;
        if (!tptr)
        {
            return false;
        }
        if (tptr == tail)
        {
            tail = curr;
        }
        x = tptr->element;
        curr->next = curr->next->next;
        delete tptr;
        return true;
    }
    void clear()
    {
        del();
        initialize();
    }
    void print()
    {
        auto *tptr = head->next;
        while (tptr)
        {
            cout << tptr->element << endl;
            tptr = tptr->next;
        }
    }
};

template <class Elem>
class DeLinkNode
{
public:
    Elem element;
    DeLinkNode *prev, *next;
    DeLinkNode(const Elem &temp = Elem(), DeLinkNode *p = nullptr, DeLinkNode *n = nullptr)
    {
        element = temp;
        prev = p;
        next = n;
    }
};
template <class Elem>
class DeLinkList
{
private:
    DeLinkNode<Elem> *head, *tail, *curr;
    void init()
    {
        head = tail = curr = new DeLinkNode<Elem>;
    }
    void del()
    {
        while (head)
        {
            curr = head;
            head = head->next;
            delete curr;
        }
    }

public:
    DeLinkList()
    {
        init();
    }
    ~DeLinkList()
    {
        del();
    }
    void prev()
    {
        auto *tptr = curr->prev;
        if (!tptr)
            return;
        curr = tptr;
    }
    void next()
    {
        auto *tptr = curr->next;
        if (!tptr)
            return;
        curr = tptr;
    }
    void assign(int n)
    {
        for (int i = 1; i <= n; i++)
        {
            auto *tptr = new DeLinkNode<Elem>;
            tptr->prev = tail;
            tail->next = tptr;
            tail = tptr;
        }
    }
    void getvalue(Elem &x)
    {
        x = curr->element;
    }
    bool insert(const Elem &x)
    {
        auto *tptr = new DeLinkNode<Elem>(x);
        if (!tptr)
        {
            return false;
        }
        tptr->next = curr->next;
        tptr->prev = curr;
        curr->next->prev = tptr;
        curr->next = tptr;
        if (tail->next)
        {
            tail = tail->next;
        }
        return true;
    }
    bool remove(Elem &x)
    {
        auto *tptr = curr->next;
        if (!tptr)
        {
            return false;
        }
        if (tptr == tail)
        {
            tail = curr;
        }
        x = tptr->element;
        tptr->next->prev = curr;
        curr->next = tptr->next;
        delete tptr;
    }
};
