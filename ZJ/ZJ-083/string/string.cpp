#include <bits/stdc++.h>
#define int long long
using namespace std;
constexpr int maxn=2e2+14;
constexpr int maxm=3e3+14;
constexpr int mod=1e9+7;
constexpr int inf=LONG_LONG_MAX>>1;

int c,t;
int n,k;
string s;
int small_(string x,string y)
{
    int m=min(x.size(),y.size());
    for(int i=0; i<m; ++i)
    {
        if(x[i]!=y[i])
        {
            if(x[i]<y[i])
            {
                return 2;
            }
            else
            {
                return -1;
            }
        }
    }
    return x.size()<y.size();
}
int he[maxm];
int qwq[maxm];
void sub2()
{
    //n-1
    //1 2 3 4 5 6 7 8 9
    //1 3 6 10 15 21 28 36 45

    while(k>=(n-1)*3)
    {
        k-=(n-1);
        s+='0';
    }
    string ss=s;
    string b="";
    int tp=k;
    while(tp>0)
    {
        b+='1';
        for(int i=1;i<=qwq[tp];++i)
        {
            b+='0';
        }
        tp-=he[qwq[tp]];
    }
    string t=ss+b;
    while(k>0)
    {
        if(k>=n-1)
        {
            k-=n-1;
            ss+='0';
        }
        else
        {
            break;
        }
        string bb="";
        int tmp=k;
        while(tmp>0)
        {
            bb+='1';
            for(int i=1;i<=qwq[tmp];++i)
            {
                bb+='0';
            }
            tmp-=he[qwq[tmp]];
        }
        if(t.size()>ss.size()+bb.size())
        {
            t=ss+bb;
        }
    }
    cout<<t<<'\n';
}
signed main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>c>>t;
    for(int i=1;i<=1000;++i)
    {
        he[i]=he[i-1]+i;
        if(he[i]>3000)
        {
            break;
        }
        qwq[he[i]]=i;
    }
    for(int j=1;j<=3000;++j)
    {
        qwq[j]=max(qwq[j],qwq[j-1]);
        //printf("%lld %lld %lld\n",j,qwq[j],he[qwq[j]]);
    }
    while(t--)
    {
        cin>>n>>k;
        cin>>s;

        int tot=0;
        for(int l=0; l<n; ++l)
        {
            string b="";
            for(int r=l; r<n; ++r)
            {
                b+=s[r];
                int lp=small_(b,s);
                if(lp==2)
                {
                    tot+=(n-r);
                    break;
                }
                else if(lp==1)
                {
                    ++tot;
                }
                else if(lp==-1)
                {
                    break;
                }
            }
        }
        //cout<<tot;
        if(k<tot)
        {
            cout<<"Impossible\n";
            continue;
        }
        if(k==tot)
        {
            cout<<s<<'\n';
            continue;
        }
        k-=tot;
        bool all_0=1;
        for(int i=0;i<n;++i)
        {
            if(s[i]=='1')
            {
                all_0=0;
            }

        }
        if(all_0==1)
        {
            sub2();
            continue;
        }

        //k-=tot;
        int len=inf;
        string ans;
        for(int l_add=0; l_add<=14; ++l_add)
        {
            int l_now_len=l_add+n;
            if(l_now_len>=len)
            {
                break;
            }
            for(int l_mask=0; l_mask<(1<<l_add); ++l_mask)
            {
                string t="";
                for(int i=0; i<l_add; ++i)
                {
                    if(l_mask&(1<<i))
                    {
                        t+='1';
                    }
                    else
                    {
                        t+='0';
                    }
                }
                t+=s;
                int l_sum=0;
                for(int l_st=l_add-1; l_st>=0; --l_st)
                {
                    string l_b="";
                    for(int l_ed=l_st; l_ed<l_now_len; ++l_ed)
                    {
                        if(l_sum>k)
                        {
                            break;
                        }
                        l_b+=t[l_ed];
                        int lp=small_(l_b,s);
                        if(lp==2)
                        {
                            l_sum+=l_now_len-l_ed;
                            break;
                        }
                        else if(lp==1)
                        {
                            ++l_sum;
                        }
                        else
                        {
                            break;
                        }
                    }
                    if(l_sum>k)
                    {
                        break;
                    }
                }
                if(l_sum>k)
                {
                    continue;
                }
                if(l_sum==k)
                {
                    len=l_now_len;
                    ans=t;
                    break;
                }
                for(int r_add=0; r_add<=14-l_add; ++r_add)
                {
                    int r_now_len=l_now_len+r_add;
                    if(r_now_len>=len)
                    {
                        break;
                    }
                    for(int r_mask=0; r_mask<(1<<r_add); ++r_mask)
                    {
                        string tt=t;
                        for(int i=0; i<r_add; ++i)
                        {
                            if(r_mask&(1<<i))
                            {
                                tt+='1';
                            }
                            else
                            {
                                tt+='0';
                            }
                        }
                        int r_sum=0;
                        for(int r_ed=r_now_len-1; r_ed>=l_now_len; --r_ed)
                        {
                            string r_b="";
                            for(int r_st=r_ed; r_st>=0; --r_st)
                            {
                                if(r_sum+l_sum>k)
                                {
                                    break;
                                }
                                r_b=tt[r_st]+r_b;
                                int lp=small_(r_b,s);
                                if(lp==2||lp==1)
                                {
                                    ++r_sum;
                                }
                            }
                            if(r_sum+l_sum>k)
                            {
                                break;
                            }
                        }
                        if(r_sum+l_sum==k)
                        {
                            len=r_now_len;
                            ans=tt;
                            break;
                        }
                    }
                }
            }
        }
        if(len==inf)
        {
            cout<<"Impossible\n";
        }
        else
        {
            cout<<ans<<'\n';
        }
    }

    return 0;
}

