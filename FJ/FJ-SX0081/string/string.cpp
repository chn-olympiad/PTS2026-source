#include<bits/stdc++.h>
#define int long long

using namespace std;

int n,m;
string s;
int check(string t)
{
    //cout << t << "\n";
    int sum = 0,pd = 0;
    for(int l = 0; l < t.size(); l++)
    {
        string t1 = "";
        for(int r = l; r < t.size(); r++)
        {
            t1 += t[r];
            sum += t1 < s;
            pd |= t1 == s;
        }
    }
    //cout << pd << " " << sum << "\n";
    if(!pd) return 0;
    return sum == m;
}
void solve1()
{    
    
    int ans = 1e9;
    string t1 = "";
    for(int i = 0; i < (1 << 15); i++)
    {
        for(int j = 0; j < 15; j++)
        {
            string t = "";
           
            int s = i;
            while(s)
            {
                if(s & 1) t = "1" + t;
                else t = "0" + t;
                s >>= 1;
            }
             for(int z = 0; z < j; z++)
                t = "0" + t;
            if(t.size() <= 15 && check(t) && ans > t.size())
            {
                ans = t.size();
                t1 = t;
            }
        }
    }
    if(ans == 1e9) cout << "Impossible\n";
    else cout << t1 << "\n";
}

const int inf = 1e9,N = 2e5 + 5;
int f[N],fa[N],f2[N];
int work2(int len)
{
    int res = 0;
    for(int i = 1; i <= n - 1; i++)
    {
        if(i > len) return res;
        res += len - i + 1;
    }
    return res;
}
int val(int k)
{
    int sum = 0;
    while(k < work2(sum))
    {
        sum++;
    }
    if(work2(sum) > k) return 0;
    return sum;
}
void solve2()
{
    string t = "";
    if(work2(n) > m)
    {
        cout << "Impossible\n";
        return ;
    }
    for(int i = 1; i <= m; i++) f[i] = inf,fa[i] = 0;
    int f1 = work2(n),n1 = n;
    //f[f1] = n;
    while(work2(n1) > m)
    {
        f[work2(n1)] = n1;
        n1++;
    }
    for(int i = f1; i <= m; i++)
    {
        for(int j = f1; j < i; j++)
        {
            int k = val(i - j);
            if(!k) continue;
            if(f[j] + 1 + k < f[i])
                f[i] = f[j] + 1 + k,fa[i] = j,f2[i] = k;
        }
    }
    int m1 = m;
    while(1)
    {
        for(int i = 1; i <= f2[m1]; i++)
            t = "0" + t;
        if(fa[m1]) t = "1" + t;
        else break;
        m1 = fa[m1];
    }
    
    //t = "1" + t;
    cout << t << "\n";
}

int work3(int len)
{
    int res = 0;
    for(int i = 1; i <= n - 1; i++)
    {
        if(i > len) return res;
        res += len - i + 1;
    }
    return res;
}
void solve3()
{
    string t = "";
    int ans = 1e9;
    //答案形似(00000)11111(11)(00000)
    for(int i = 0; i <= 100; i++)
    {
        //i代表第一部分，j第二，l第三
        if(i > ans) break;
        for(int j = 0; j <= 300; j++)
        {
            if(i + j > ans) break;
            for(int l = 0; l <= 100; l++)
            {
                if(i + j + l > ans) break;
                int len = n + i + j + l;
                int sum_i = (len + 1 + n + j + l) * i / 2;
                int sum_j = work3(n + j) + (n - 1) * l;
                int sum_l = (l + 1) * l / 2;
                if(sum_i + sum_j + sum_l == m && ans > len)
                {
                    ans = len;
                    t = "";
                    for(int z = 1; z <= i; z++)
                        t += "0";
                    for(int z = 1; z <= n + j; z++)
                        t += "1";
                    for(int z = 1; z <= l; z++)
                        t += "0";
                }
            }
        }
    }

    if(ans == 1e9) cout << "Impossible\n";
    else cout << t << "\n";
}

int sum1,sum0;
int work4(int len)
{
    int res = (len + 1) * len / 2;
    res += (len - sum0) * sum1;
    res += sum1 - 1;
    return res;
}
int work4_1(int len)
{
    return (len + 1) * len / 2;
}
void solve4()
{
    sum1 = sum0 = 0;
    //int p = -1;
    for(int i = 0; i < n; i++)
        sum0 += s[i] == '0',
        sum1 += s[i] == '1'; 
    if(sum0 == n)
    {
        solve2();
        return ;
    }
    if(work4(sum0) > m)
    {
        cout << "Impossible\n";
        return ;
    }

    int l = 0,r = 1e4,res = 0;
    while(l <= r)
    {
        int mid = (l + r) >> 1;
        if(work4(mid + sum0) <= m)
        {
            res = mid;
            l = mid + 1;
        }
        else r = mid - 1;
    }
    m -= work4(res + sum0);
    string t = "";
    for(int i = 1; i <= res; i++)
        t += "0";
    t += s;

    int cnt = 0;
    while(m)
    {
        int l = 0,r = 1e4,res = 0;
        while(l <= r)
        {
            int mid = (l + r) >> 1;
            if(work4(mid) <= m)
            {
                res = mid;
                l = mid + 1;
            }
            else r = mid - 1;
        }
        m -= work4(res);
        if(cnt) t += "1";
        cnt++;
        for(int i = 1; i <= res; i++)
            t += "0";
    }
    cout << t << "\n";
}

void solve5()
{
    cout << "Impossible\n";
}

signed main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int c,T;
    cin >> c >> T;
    //cout << c << "\n";
    ///cout << "-1\n";
    while(T--)
    {
        cin >> n >> m >> s;
         if(c <= 3)
            solve1();
        else if(c >= 4 && c <= 6)
            solve2();
        else if(c >= 7 && c <= 9)
            solve3();
        else if(c >= 10 && c <= 12)
            solve4();
        else 
            solve5();
    }
   
}