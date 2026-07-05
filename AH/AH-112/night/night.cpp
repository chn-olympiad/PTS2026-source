#include <bits/stdc++.h>
using namespace std;
deque<int> a, b;
bool check(int n, deque<int> a, deque<int> b, deque<int> op)
{
    // cout<<"="<<n<<"\n";
    // deque<int> aaa = a, bbb = b;
    // while (!aaa.empty())
    // {
    //     cout << aaa.front() << " ";
    //     aaa.pop_front();
    // }
    // cout << "\n";
    // while (!bbb.empty())
    // {
    //     cout << bbb.front() << " ";
    //     bbb.pop_front();
    // }
    // cout << "\n";
    // cout << "======\n";
    if (n == 0)
    {
        // while (!op.empty())
        // {
        //     cout << op.front() << " ";
        //     op.pop_front();
        // }

        if (a == b)
        {
            cout << "Yes\n";
            while (!op.empty())
            {
                cout << op.front();
                if (op.size() > 1)
                    cout << " ";
                op.pop_front();
            }
            cout << "\n";
            return 1;
        }
        else
            return 0;
    }
    deque<int> a1 = a, a2 = a, op1 = op, op2 = op;
    int x, y;

    x = a1.front(); a1.pop_front();
    y = a1.front(); a1.pop_front();
    a1.push_back(x ^ y);
    op1.push_back(1);
    if (check(n - 1, a1, b, op1))
        return 1;

    x = a2.back(); a2.pop_back();
    y = a2.back(); a2.pop_back();
    a2.push_front(x ^ y);
    op2.push_back(2);
    if (check(n - 1, a2, b, op2))
        return 1;

    return 0;
}
int main()
{
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);

    ios::sync_with_stdio(false);
    cin.tie(0);
    int c, t;
    cin >> c >> t;
    while (t--)
    {
        a.clear(); b.clear();
        int n, m;
        cin >> n >> m;
        for (int i = 1, x; i <= n; i++)
        {
            cin >> x;
            a.push_back(x);
        }
        for (int i = 1, x; i <= m; i++)
        {
            cin >> x;
            b.push_back(x);
        }

        deque<int> op;
        if (check(n - m, a, b, op) == 0)
            cout << "No\n";
    }
    return 0;
}
// 燃尽了。。。有点思路还是没写出来...拼尽全力无法战胜
//
// #include <bits/stdc++.h>
// using namespace std;
// deque<int> a, b;
// const int LEN = 250 + 5;
// bool check(int n, deque<int> a, deque<int> b, deque<int> op)
// {
//     // cout<<"="<<n<<"\n";
//     // deque<int> aaa = a, bbb = b;
//     // while (!aaa.empty())
//     // {
//     //     cout << aaa.front() << " ";
//     //     aaa.pop_front();
//     // }
//     // cout << "\n";
//     // while (!bbb.empty())
//     // {
//     //     cout << bbb.front() << " ";
//     //     bbb.pop_front();
//     // }
//     // cout << "\n";
//     // cout << "======\n";


//     if (n == 0)
//     {
//         if (a == b)
//         {
//             cout << "Yes\n";
//             while (!op.empty())
//             {
//                 cout << op.front();
//                 if (op.size() > 1)
//                     cout << " ";
//                 op.pop_front();
//             }
//             cout << "\n";
//             return 1;
//         }
//         else
//             return 0;
//     }
//     if (a.size() * b.size() == 0)
//         return 0;
//     if ((2 * b.size() <= a.size()) || (a.size() - (a.size() - b.size()) * 2 <= 1)) // 2m <= n，没有数字可以幸存；幸存长度 >1 才有用
//     {
//         // cout << "###1\n";
//         deque<int> a1 = a, a2 = a, op1 = op, op2 = op;
//         int x, y;

//         x = a1.front(); a1.pop_front();
//         y = a1.front(); a1.pop_front();
//         if (x >= 0 && y >= 0)
//         {
//             a1.push_back(x ^ y);
//             op1.push_back(1);
//             if (check(n - 1, a1, b, op1))
//                 return 1;
//         }

//         x = a2.back(); a2.pop_back();
//         y = a2.back(); a2.pop_back();
//         if (x >= 0 && y >= 0)
//         {
//             a2.push_front(x ^ y);
//             op2.push_back(2);
//             if (check(n - 1, a2, b, op2))
//                 return 1;
//         }
//     }
//     else // 如果 2m > n，轮不完一轮，必定有数字原样剩下来
//     {
//         // cout << "###2\n";
//         int len = a.size() - (a.size() - b.size()) * 2; // a 中能原样保留下来的长度
//         deque<int> a_copy = a, b_copy = b;
//         int arr[LEN], brr[LEN], p1 = 0, p2 = 0;
//         while (!a_copy.empty())
//         {
//             ++p1;
//             arr[p1] = a_copy.front();
//             a_copy.pop_front();
//         }
//         while (!b_copy.empty())
//         {
//             ++p2;
//             brr[p2] = b_copy.front();
//             b_copy.pop_front();
//         }
//         for (int i = 1; i <= a.size() - len + 1; i++)
//         {
//             deque<int> tempa, tempb;
//             tempa.clear(); tempb.clear(); 
//             for (int j = 1; j <= b.size() - len + 1; j++)
//             {
//                 bool flag = 1;
//                 for (int k = 0; k <= len - 1; k++)
//                     if (arr[i + k] != brr[j + k])
//                         flag = 0;
//                 if (flag == 1)
//                 {
//                     for (int l = 1; l < i; l++)
//                         tempa.push_back(arr[l]);
//                     tempa.push_back(-1);
//                     for (int r = i + len; r <= a.size(); r++)
//                         tempa.push_back(arr[r]);

//                     for (int l = 1; l < j; l++)
//                         tempb.push_back(brr[l]);
//                     tempb.push_back(-1);
//                     for (int r = j + len; r <= b.size(); r++)
//                         tempb.push_back(brr[r]);
                    
//                     // cout << "\n#" << len << "#\n";

//                     if (check(n, tempa, tempb, op) == 1)
//                         return 1;
//                 }
//             }
//         }
//     }
//     return 0;
// }
// int main()
// {
//     // freopen("night.in", "r", stdin);
//     // freopen("night.out", "w", stdout);

//     ios::sync_with_stdio(false);
//     cin.tie(0);
//     int c, t;
//     cin >> c >> t;
//     while (t--)
//     {
//         a.clear(); b.clear();
//         int n, m;
//         cin >> n >> m;
//         for (int i = 1, x; i <= n; i++)
//         {
//             cin >> x;
//             a.push_back(x);
//         }
//         for (int i = 1, x; i <= m; i++)
//         {
//             cin >> x;
//             b.push_back(x);
//         }

//         deque<int> op;
//         if (check(n - m, a, b, op) == 0)
//             cout << "No\n";
//     }
//     return 0;
// }
