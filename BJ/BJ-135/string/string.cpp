#include<bits/stdc++.h>
#define faster ios::sync_with_stdio(0),cin.tie(0),cout.tie(0) 
#define LL long long
using namespace std;
const int N=3005;
int testid,T,n,k,a[N],b[N],ans;
char s[N];
int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    faster;
    cin >> testid >> T;
    while(T--)
    {
        cin >> n >> k;
        for(int i=1;i<=n;i++)
        {
            cin >> s[i];
            a[i]=s[i]-'0';
        }
        ans=0;
        if(testid<=3)
        {
            // for(int len=4;len<=4;len++)
            for(int len=n;len<=15;len++)
            {
                // for(int sta=10;sta<=10;sta++)
                for(int sta=0;sta<(1<<len);sta++)
                {
                    int cnt=0,flag=0;
                    for(int j=1;j<=len;j++)b[j]=bool(sta&(1<<j-1));
                    // for(int j=1;j<=len;j++)cout << b[j] <<'!';
                    for(int l=1;l<=len;l++)
                    {
                        int sml=0;
                        for(int r=l;r<=len;r++)
                        {
                            if(sml==0&&a[r-l+1]==b[r])
                            {
                                if(r-l+1==n)flag=1;
                                else cnt++;
                            }
                            else if(sml==0&&a[r-l+1]<b[r])
                            {
                                break;
                            }
                            else
                            {
                                sml=1;
                                cnt++;
                            }
                            if(r-l+1==n)
                            {
                                if(sml)cnt+=len-r;
                                break;
                            }
                        }
                    }
                    // if(sta==10&&len==4)
                    // {
                    //     cout << cnt <<' '<< flag <<'\n';
                    // }
                    if(cnt==k&&flag)
                    {
                        for(int j=1;j<=len;j++)
                        {
                            cout << b[j];
                        }
                        cout << '\n';
                        ans=1;
                        break;
                    }
                }
                if(ans)break;
            }
            if(ans==0)
            {
                cout << "Impossible\n";
            }
        }
    }
    return 0;
}