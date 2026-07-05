#include<bits/stdc++.h>
using namespace std;
const int maxn=205;
typedef long long ll;
int c,T,n;
ll k;
string s;
ll sum[3005];
string ss[3005];
ll num[205];
int numget(int k,int l,int r)
{
    int now = k%(1<<(r+1))>>l;
    int len = r-l+1;
    return (now<<(24-len))+len;
}
int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    scanf("%d%d",&c,&T);
    while(T--)
    {
        scanf("%d%lld",&n,&k);
        cin>>s;
        if(c<=3)
        {
            int snum=0;
            for(int i=0; i<n; ++i)
            {
                snum<<=1;
                snum+=s[i]-'0';
            }
            snum=numget(snum,0,n-1);
            bool f=0;
            for(int i=1; i<=15; ++i)
            {
                for(int v=0; v<(1<<i); ++v)
                {
                    bool ff=0;
                    int ans=0;
                    for(int l=0; l<i; ++l)
                        for(int r=l; r<i; ++r)
                        {
                            int now=numget(v,l,r);
                            if(now==snum)
                            {
                                ff=1;
                            }
                            if(now<snum)
                            {
                                ++ans;
                            }
                        }
                    if(ff && ans==k)
                    {
                        int as[20];
                        for(int j=1; j<=i; ++j)
                        {
                            as[j]=v%2;
                            v/=2;
                        }
                        for(int j=i; j>0; --j)
                            printf("%d",as[j]);
                        printf("\n");
                        f=1;
                        break;
                    }
                }
                if(f)
                    break;
            }
            if(!f)
                printf("Impossible\n");
            continue;
        }



        if(4<=c && c<=6)
        {
            memset(sum,0x3f,sizeof(sum));
            memset(num,0,sizeof(0));
            for(int i=1; i<=n-1; ++i)
            {
                num[i]=1LL*i*(i+1)/2;
                sum[num[i]]=i;
                ss[i]=ss[i-1]+'0';
                //printf("i=%d ",i);
                //cout<<ss[i]<<endl;
            }
            num[n]=num[n-1]+n-1;
            sum[num[n]]=n;
            ss[num[n]]=ss[n-1]+'0';
            if(num[n]>k)
            {
                printf("Impossible\n");
                continue;
            }
            for(int i=num[n]+1; i<=k; ++i)
            {
                for(int j=1; j<n; ++j)
                {
                    if(1+j+sum[i-num[j]]<sum[i] && sum[i-num[j]]>=n)
                    {
                        sum[i]=1+j+sum[i-num[j]];
                        ss[i]=ss[j]+'1'+ss[i-num[j]];
                        /*
                        if(ss[i].length()!=sum[i])
                        {
                            printf("er1 i=%d\n",i);
                        }
                        */
                    }

                }
                if(1+sum[i-(n-1)]<sum[i] && sum[i-(n-1)]>=n)
                {
                    sum[i]=sum[i-(n-1)]+1;
                    ss[i]=ss[i-(n-1)]+'0';
                    /*
                    if(ss[i].length()!=sum[i])
                        {
                            printf("er2 i=%d\n",i);
                        }
                    */
                }

            }
            //printf("%lld\n",sum[k]);
            cout<<ss[k]<<endl;
        }
    }
}
