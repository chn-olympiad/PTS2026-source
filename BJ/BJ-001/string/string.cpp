#include<iostream>
#include<cstring>
using namespace std;
int n,k;
string s;
int dp2[2001],lst2[2001];
inline int val2(int x,int y)
{
    if(x < y) return x*(x+1)/2;
    if(x == y) return x*(x+1)/2-1;
    if(x > y) return (2*x-y+2)*(y-1)/2;
}
int len1,findans;
char ans1[16],now1[16];
bool cmp(int l,int r)
{
    for(int i = 0;i < min(n,r-l+1);i++)
    {
        if(s[i] < now1[l+i]) return 0;
        if(s[i] > now1[l+i]) return 1;
    }
    return r-l+1 < n;
}
bool check1(int x)
{
    // including s
    if(x < n) return 0;
    bool flag1 = 0;
    for(int i = 1;i <= x-n+1;i++)
    {
        bool finds = 1;
        for(int j = 0;j < n;j++)
            if(now1[i+j] != s[j])
            {
                finds = 0;
                break;
            }
        if(finds)
        {
            flag1 = 1;
            break;
        }
    }
    if(!flag1) return 0;
    // sub-strings
    int cnt = 0;
    for(int l = 1;l <= x;l++)
        for(int r = l;r <= x;r++)
            cnt += cmp(l,r);
    return cnt == k;
}
void dfs1(int x)
{
    if(check1(x-1))
    {
        findans = 1;
        if(x-1 < len1)
        {
            len1 = x-1;
            memcpy(ans1,now1,sizeof(ans1));
        }
    }
    if(x > 15) return;
    now1[x] = '0'; dfs1(x+1);
    now1[x] = '1'; dfs1(x+1);
}
int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int C,T; cin >> C >> T;
    while(T--)
    {
        cin >> n >> k; cin >> s;
        if(C <= 3)
        {
            len1 = 16; findans = 0; dfs1(1);
            if(findans)
            {
                // cout << len1 << endl;
                for(int i = 1;i <= len1;i++) cout << ans1[i];
                puts("");
            }
            else puts("Impossible");
        }
        else if(C <= 6)
        {
            if(n*(n+1)/2-1 > k)
            {
                puts("Impossible");
                continue;
            }
            memset(dp2,0x3f,sizeof(dp2));
            dp2[0] = 0;
            for(int i = k;i >= 1;i--)
            {
                if(val2(i,n) > k) continue;
                if(i < n) dp2[0] = 0x3f3f3f3f;
                for(int j = 0;j <= k-val2(i,j);j++)
                    if(dp2[j+val2(i,n)] > dp2[j]+(i+1))
                    {
                        dp2[j+val2(i,n)] = dp2[j]+(i+1);
                        lst2[j+val2(i,n)] = i;
                    }
            }
            int pos = k;
            while(pos)
            {
                for(int i = 1;i <= lst2[pos];i++) printf("0");
                pos -= val2(lst2[pos],n);
                if(pos) printf("1");
            }
            puts("");
        }
        else if(C <= 9)
        {
            int flag = 0;
            for(int i = 1;i <= 2000;i++)
            {
                int p = k-i*(i+1)/2+i-n+1;
                if(0 <= p && p <= i-n)
                {
                    flag = 1;
                    for(int j = 1;j <= p;j++) printf("0");
                    for(int j = p+1;j <= p+n;j++) printf("1");
                    for(int j = p+n+1;j <= i;j++) printf("0");
                    puts("");
                    break;
                }
            }
            if(!flag) puts("Impossible");
        }
    }
    return 0;
}
