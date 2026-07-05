#include <bits/stdc++.h>
using namespace std;

int cid,T;
int n,k;
string s;
int sum[100];
int mn[2010],lst[2010];
void solve()
{
    cin >> n >> k;
    cin >> s;
    s = ' ' + s;
    if(cid >= 4 && cid <= 6)
    {
        for(int i=1;i<=2000;i++) mn[i] = i*2,lst[i] = 1;
        for(int i=1;i<=n-1;i++)
        {
            sum[i] = sum[i-1] + i;
            for(int x=sum[i];x<=2000;x++)
            {
                if(mn[x] > mn[x-sum[i]] + i + 1)
                {
                    mn[x] = mn[x-sum[i]] + i + 1;
                    lst[x] = i;
                }
            }
        }
        int nowsum = sum[n-1];
        nowsum += n-1;
        if(nowsum > k)
        {
            cout << "Impossible\n";
            return;
        }
        int ans = INT_MAX,nowcnt=n,cnt=0;
        ans = n + mn[k-nowsum];
        while(nowsum + n - 1 <= k)
        {
            s.push_back('0');
            nowsum += n-1;
            nowcnt ++;
            if(ans > nowcnt + mn[k-nowsum])
            {
                ans = nowcnt + mn[k-nowsum];
                cnt=0;
            }
            else cnt++;
        }
        while(cnt)
        {
            s.pop_back();
            cnt--;
            nowsum -= n-1;
        }
        nowsum = k-nowsum;
        while(nowsum)
        {
            s.push_back('1');
            for(int i=1;i<=lst[nowsum];i++) s.push_back('0');
            nowsum -= sum[lst[nowsum]];
        }
        s.erase(s.begin());
        cout << s << '\n';
    }
    else
    {
        bool ANS=0;
        for(int m=n;m<=15;m++)
        {
            if(ANS) break;
            int S = (1<<m) - 1;
            for(int nows=S;nows>=0;nows--)
            {
                string s1;
                for(int i=0;i<m;i++)
                {
                    if((nows>>i) & 1) s1.push_back('1');
                    else s1.push_back('0');
                }
                s1 = ' ' + s1;
                bool fl=0;
                for(int i=1;i+n-1<=m;i++)
                {
                    bool fl1=1;
                    for(int j=i;j<=i+n-1;j++)
                    {
                        if(s1[j] != s[j-i+1])
                        {
                            fl1 = 0;
                            break;
                        }
                    }
                    if(fl1)
                    {
                        fl = 1;
                        break;
                    }
                }
                if(!fl) continue;
                int cnt=0;
                for(int i=1;i<=m;i++)
                {
                    bool fl=0;
                    for(int j=i;j<=m;j++)
                    {
                        if(s1[j] < s[j-i+1]) fl=1;
                        if(fl) {cnt++;continue;}
                        if(s1[j] > s[j-i+1] || j>=i+n-1) break;
                        cnt++;
                    }
                }
                if(cnt == k)
                {
                    s1.erase(s1.begin());
                    cout << s1 << '\n';
                    ANS = 1;
                    break;
                }
            }
        }
        if(!ANS) cout << "Impossible\n";
    }
}
void init()
{

}

int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin >> cid >> T;
    while(T--)
    {
        solve();
        init();
    }
}