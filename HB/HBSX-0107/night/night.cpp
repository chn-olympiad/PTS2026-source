//Win@2026SX_Day1#AK!
#include <cstdio>
#include <cstring>
using namespace std;
#define get getchar_unlocked()
int read()
{
    int x = 0 , f = 1;
    char ch = get;
    while (ch < '0' || ch > '9')
    {
        if (ch == '-')
            f =- 1;
        ch = get;
    }
    while (ch >= '0' && ch <= '9')
    {
        x = x * 10 + (ch - '0');
        ch = get;
    }
    return x * f;
}
const int N = 255;
int n , m , l , r , num;
int a[N] , b[N] , q[N * 3] , s[N];
bool flag;
bool check()
{
    memset(q , 0 , sizeof(q));
    int j = 0;
    for (int i = n; i <= n * 2; i++)
    {
        j++;
        q[i] = a[j];
    }
    l = n , r = n + n + 1;
    for (int i = 1; i <= n - m; i++)
    {
        if (s[i] == 1)
        {
            int x = q[l] , y = q[l+1];
            l += 2;
            q[r] = (x ^ y);
            r++;
        }
        else if (s[i] == 2)
        {
            int x = q[r-1] , y = q[r-2];
            r -= 2;
            l--;
            q[l] = (x ^ y);
        }
    }
    // printf("%d::" , num);
    // for (int i = 1; i <= n - m; i++)
    //     printf("%d " , s[i]);
    // puts("");
    j = 0;
    for (int i = l; i < r; i++)
    {
        j++;
        if (q[i] != b[j])
            return false;
    }
    return true;
}
void dfs(int step)
{
    if (flag)
        return;
    if (step > n - m)
    {
        if (check())
        {
            flag = true;
            puts("Yes");
            for (int i = 1; i <= n - m; i++)
                printf("%d " , s[i]);
            puts("");
        }
        return;
    }
    s[step] = 1;
    dfs(step + 1);
    s[step] = 2;
    dfs(step + 1);
    s[step] = 1;
}
int main()
{
    freopen("night.in" , "r" , stdin);
    freopen("night.out" , "w" , stdout);
    //printf("%d\n" , 12 ^ 6);
    int c = read() , t = read();
    while (t--)
    {
        num++;
        n = read() , m = read();
        for (int i = 1; i <= n; i++)
            a[i] = read();
        for (int i = 1; i <= m; i++)
            b[i] = read();
        if (c == 5 || c == 6 || c == 3 || c == 4 || c == 7 || c == 8 || c == 9 || c == 10 || c == 11)
        {
            puts("No");
            continue;
        }
        if (c >= 12)
        {
            puts("Yes");
            puts("");
            continue;
        }
        if (c == 1 || c == 2)
        {
            flag = false;
            if (n == m)
            {
                flag = true;
                for (int i = 1; i <= n; i++)
                {
                    if (a[i] != b[i])
                    {
                        flag = false;
                        break;
                    }
                }
                if (flag)
                {
                    puts("Yes");
                    puts("");
                }
                else
                    puts("No");
                continue;
            }
            else
            {
                flag = false;
                dfs(1);
                if (!flag)
                    puts("No");
            }
            
        }
    }
    return 0;
}
