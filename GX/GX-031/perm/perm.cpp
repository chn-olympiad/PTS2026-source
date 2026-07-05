#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N = 3e4;
int number;

int que_mem[N + 5];
void init(int c, int t)
{
    number = c;
    return;
}
int check(int x, int k)
{
    int qry = que_mem[x];
    return qry <= k ? 0 : qry;
}
int check_no(int l, int r, int k)
{
    int qry = query(l, r);
    return qry <= k ? 0 : qry;
}
void putvec(vector<int>& v) { for (int val : v) { cout << val << ' '; } cout << '\n'; }
vector<int> perm(int n)
{
    vector<int> res(n);
    if (number == 9 || number == 10)
    {
        for (int i = 0; i < n; ++i) { que_mem[i] = query(0, i); }
        res[0] = 0;
        int ind, lst = 1, chk, p = 1;
        for (ind = 1; ind < n; ind = chk)
        {
            int L = lst, R = n - 1; chk = n;
            while (L < R)
            {
                int mid = (L + R) >> 1; int tmp = check(mid, ind);
                if (tmp) { R = mid; chk = tmp; } else { L = mid + 1; }
            }
            for (int i = ind + 1; i < chk; ++i)
            {
                while (p < n && res[p]) { ++p; }
                res[p] = i;
            }
            res[L] = ind; lst = L + 1;
        }
    }
    else if (number == 11 || number == 12)
    {
        int ql, qr;
        int L = 0, R = n - 1;
        while (L < R)
        {
            int mid = (L + R) >> 1;
            if (query(0, mid)) { R = mid; }
            else { L = mid + 1; }
        }
        ql = qr = L;
        for (int i = 1; i < n; ++i)
        {
            if (L > n >> 1)
            {
                if (qr + 1 < n && query(ql, qr + 1) == i + 1) { res[++qr] = i; }
                else { res[--ql] = i; }
            }
            else
            {
                if (ql > 0 && query(ql - 1, qr) == i + 1) { res[--ql] = i; }
                else { res[++qr] = i; }
            }
        }
    }
    else
    {
        int pos0, ql, qr;
        for (int i = 0; i < n; ++i) { if (query(i, i)) { pos0 = i; break; } }
        res[pos0] = 0; ql = qr = pos0;
        int ind, chk, pl = pos0 - 1, pr = pos0 + 1;
        for (ind = 1; ind < n; ind = chk)
        {
            int L, R;
            //cout << ind << '\n';
            if (query(0, qr) > ind)
            {
                //cout << "Y\n";
                L = 0, R = ql - 1;
                while (L < R)
                {
                    int mid = (L + R + 1) >> 1; int tmp = check_no(mid, qr, ind);
                    if (tmp) { L = mid; } else { R = mid - 1; }
                }
                chk = query(L, qr); ql = L;
            }
            else
            {
                //cout << "N\n";
                L = qr + 1, R = n - 1, chk = n;
                while (L < R)
                {
                    int mid = (L + R) >> 1; int tmp = check_no(ql, mid, ind);
                    if (tmp) { R = mid; } else { L = mid + 1; }
                }
                chk = query(ql, L); qr = L;
            }
            for (int i = ind + 1; i < chk; ++i)
            {
                while (pr < qr && res[pr]) { ++pr; }
                if (pr >= qr || res[pr])
                {
                    while (pl > ql && res[pl]) { --pl; }
                    res[pl] = i;
                }
                else { res[pr] = i; }
            }
            res[L] = ind;
            //cout << ind << ": [" << ql << ", " << qr << "] "; putvec(res);
            //cout << "Chk: " << chk << '\n';
        }
    }
    //putvec(res);
    return res;
}
