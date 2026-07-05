#include <bits/stdc++.h>
using namespace std;
vector<int> ans,tmp;
int len,k,minn,hav,num;
string s,t,ans1="";

int p;

int check_small(int n)
{
    int cnt=0,b,w;
    for (int l=0;l<n;l++)
    {
        w=0;
        for (int r=l;r<n;r++)
        {
            if (t[r]<s[w])
            {
                cnt+=n-r;
                break;
            }
            if (t[r]>s[w])
            {
                break;
            }
            w++;
            if (w>=len)
            {
                break;
            }
            cnt++;
        }
    }
    return cnt;
}

bool in(int n)
{
    int b;
    if (n<len)
    {
        return false;
    }
    b=0;
    for (int i=0;i<len;i++)
    {
        b=(b<<1);
        if (t[i]=='1')
        {
            b++;
        }
    }
    if (b==num)
    {
        return true;
    }
    for (int i=len;i<n;i++)
    {
        if (t[i-len]=='1')
        {
            b-=(1<<(len-1));
        }
        b=(b<<1);
        if (t[i]=='1')
        {
            b++;
        }
        if (b==num)
        {
            return true;
        }
    }
    return false;
}

void dfs(int w)
{
    if (w>=17)
    {
        return;
    }
    if (w>=minn)
    {
        return;
    }
    if (w>=len && w<minn)
    {
        if (check_small(w)==k && in(w)==1)
        {
            hav=1;
            minn=w;
            ans1=t;
            return;
        }
    }
    t[w]='1';
    dfs(w+1);
    t[w]='0';
    dfs(w+1);
}

int calc_len(int x)
{
    return x*(x+1)/2-1;
}

void print2()
{
    int temp=ans.size(),x;
    for (int i=0;i<temp;i++)
    {
        x=ans[i];
        for (int j=1;j<=x;j++)
        {
            printf("0");
        }
        if (i!=temp-1)
        {
            printf("1");
        }
    }
    printf("\n");
}

int check_len(vector<int> ch)
{
    int res=0;
    for (auto x:ch)
    {
        res+=x;
        res++;
    }
    res--;
    return res;
}

void solve2()
{
    ans.clear();
    if (calc_len(len)>k)
    {
        cout<<"Impossible"<<endl;
        return;
    }
    if (len==1)
    {
        cout<<"Impossible"<<endl;
        return;
    }
    int temp,start,l,r,mid,b,rk,minn=1e9;
    k-=calc_len(len);
    temp=k/(len-1);
    k=k%(len-1);
    rk=k;
    start=len+temp;
    ans.push_back(1e9);
    for (int i=1;i<=len+10;i++)
    {
        if (start<len)
        {
            break;
        }
        k=rk;
        tmp.clear();
        tmp.push_back(start);
        while (k>0)
        {
            l=1;
            r=len-1;
            b=1;
            while (l<=r)
            {
                mid=(l+r)/2;
                if (calc_len(mid)+1<=k)
                {
                    b=mid;
                    l=mid+1;
                }
                else
                {
                    r=mid-1;
                }
            }
            tmp.push_back(b);
            k-=calc_len(b)+1;
        }
        if (check_len(tmp)<check_len(ans))
        {
            ans=tmp;
        }
        rk+=len-1;
        start--;
    }
    print2();
}

int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int c,cas;
    cin>>c>>cas;
    while (cas--)
    {
        cin>>len>>k;
        cin>>s;
        if ((c>=1 && c<=3) || c>=7)
        {
            num=0;
            for (int i=0;i<len;i++)
            {
                num=(num<<1);
                if (s[i]=='1')
                {
                    num++;
                }
            }
            t="111111111111111111";
            minn=1e9;
            hav=0;
            dfs(0);
            if (hav==0)
            {
                cout<<"Impossible"<<endl;
            }
            else
            {
                for (int i=0;i<minn;i++)
                {
                    cout<<ans1[i];
                }
                cout<<endl;
            }
        }
        else if (c>=4 && c<=6)
        {
            solve2();
        }
    }
    fclose(stdout);
    fclose(stdin);
    return 0;
}
