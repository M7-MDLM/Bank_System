#pragma once
#include <iostream>
#include <vector>
#include <functional>

using namespace std;

///////////////////////////////////////////////////////////////////////////
//////////////////////////// clsVector<T> /////////////////////////////////
///////////////////////////////////////////////////////////////////////////
/*
  T = نوع العناصر داخل الـ vector (int, string, clsObject, أي struct ...).
  ترسل الـ vector (بالمرجع &) والدالة تعدّل عليه مباشرة وهي void.

        vector<int> V = {5, 3, 5, 9};
        clsVector<int>::RemoveByIndex(V, 1);                  // V = {5, 5, 9}
        clsVector<int>::RemoveFirstItem(V, 5);                // V = {5, 9}

        vector<clsObject> Objects = ...;
        clsVector<clsObject>::RemoveByIndex(Objects, 2);

  الدوال void: إذا كان Index خارج الحدود أو العنصر غير موجود، لا يحدث شيء.
  للتأكد قبل الحذف استخدم IsIndexValid أو ContainsItem.
*/

template <typename T>
class clsVector
{
public:

    // =====================================================================
    //                     Size / IsIndexValid / Find
    // =====================================================================
    static int Size(const vector<T>& vItems) { return static_cast<int>(vItems.size()); }

    static bool IsIndexValid(const vector<T>& vItems, int Index)
    {
        return (Index >= 0 && Index < Size(vItems));
    }

    // مكان أول عنصر يساوي Item، أو -1 (النوع T يحتاج عملية ==)
    static int FindItem(const vector<T>& vItems, const T& Item)
    {
        for (int i = 0; i < Size(vItems); i++)
        {
            if (vItems[i] == Item)
                return i;
        }
        return -1;
    }

    static bool ContainsItem(const vector<T>& vItems, const T& Item) { return FindItem(vItems, Item) != -1; }

    static int CountItem(const vector<T>& vItems, const T& Item)
    {
        int Counter = 0;
        for (const T& Current : vItems)
        {
            if (Current == Item)
                Counter++;
        }
        return Counter;
    }

    // =====================================================================
    //                              Remove
    // =====================================================================

    // يحذف العنصر الموجود في المكان Index (يبدأ من 0)
    static void RemoveByIndex(vector<T>& vItems, int Index)
    {
        if (!IsIndexValid(vItems, Index))
            return;

        vItems.erase(vItems.begin() + Index);
    }

    // يحذف أول عنصر يساوي Item
    static void RemoveFirstItem(vector<T>& vItems, const T& Item)
    {
        RemoveByIndex(vItems, FindItem(vItems, Item));   // -1 (غير موجود) تُتجاهل
    }

    // يمشي على الـ vector ويحذف كل عنصر يحقق الشرط
    // مثال: RemoveItemsIf(V, [](const clsObject& O) { return O.Id == 5; });
    static void RemoveItemsIf(vector<T>& vItems, const function<bool(const T&)>& Condition)
    {
        int i = 0;
        while (i < Size(vItems))
        {
            if (Condition(vItems[i]))
                vItems.erase(vItems.begin() + i);   // بعد الحذف يتقدم العنصر التالي إلى نفس المكان
            else
                i++;
        }
    }

    // يحذف كل العناصر التي تساوي Item
    static void RemoveAllItems(vector<T>& vItems, const T& Item)
    {
        RemoveItemsIf(vItems, [&Item](const T& Current) { return Current == Item; });
    }

    // =====================================================================
    //                   ForEachItem / PrintItems (يمشي على العناصر)
    // =====================================================================
    // Action(العنصر, مكانه) يُنفَّذ لكل عنصر
    static void ForEachItem(const vector<T>& vItems, const function<void(const T&, int)>& Action)
    {
        for (int i = 0; i < Size(vItems); i++)
            Action(vItems[i], i);
    }

    // يطبع العناصر (النوع T يجب أن يدعم cout <<)
    static void PrintItems(const vector<T>& vItems, const string& Separator = " ")
    {
        for (int i = 0; i < Size(vItems); i++)
            cout << (i > 0 ? Separator : "") << vItems[i];
        cout << endl;
    }
};
