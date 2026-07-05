#include<bits/stdc++.h>
#define pr pair
#define f first
#define s second
#define ll long long
#define mp make_pair
#define pii pr<int,int>
#define piii pr<int,pii>
using namespace std;
int a[252],b[252];
vector<int> cons(deque<int> ag,int n,int m,int i)
{
//    cout<<"C "<<n<<' '<<m<<' '<<i<<endl;
//    for(int i=0;i<n;i++) cout<<a[i]<<' ';
//    cout<<endl;
//    for(int i=0;i<m;i++) cout<<b[i]<<' ';
//    cout<<endl;
//    for(int j:ag) cout<<j<<' ';
//    cout<<endl;
    vector<int> rt;
    while(m<n)
    {
        m++;
        if(i<=n)
        {
            int g=ag.front();
            if(g>1&&i+g<=n)
            {
                i+=g;
                rt.push_back(2);
                ag.pop_front();
                ag.push_back(2);
                ag.push_back(g-2);
            }
            else if(i)
            {
                g=ag.back();
                i=(i+n*2-g)%(n*2);
                rt.push_back(1);
                ag.pop_back();
                ag.push_front(1);
                ag.push_front(g-1);
            }
            else
            {
                g=ag.back();
                i=n*2-g;
                rt.push_back(1);
                ag.pop_back();
                ag.push_front(2);
                ag.push_front(g-2);
            }
        }
        else
        {
            int g=ag.back();
            if(g%3==1&&g>1&&i-g>=n)
            {
                i-=g;
                rt.push_back(1);
                ag.pop_back();
                ag.push_front(2);
                ag.push_front(g-2);
            }
            else
            {
                g=ag.front();
                i=(i+g)%(n*2);
                rt.push_back(2);
                ag.pop_front();
                ag.push_back(1);
                ag.push_back(g-1);
            }
        }
    }
    for(int j:ag) assert(j==1);
    assert(i==0);
    reverse(rt.begin(),rt.end());
    return rt;
}
const int bts=256;
int pf[252];
int w[252];
bitset<bts> hd[256];
bitset<bts> tr[252][252];
bitset<bts> eq[252];
bitset<bts> ok[252];
bitset<bts> ca[3];
int cv[252];
bitset<bts> dp[252][3];
bitset<bts> ls,io;
int pv[252];
void sl()
{
    int n,m;
    cin>>n>>m;
    for(int i=0;i<n;i++) cin>>a[i];
    for(int i=0;i<m;i++) cin>>b[i];
    for(int j=0;j<n;j++)
    {
        for(int i=0;i<n;i++) pf[i+1]=pf[i]^a[(i+j)%n],w[i]=pf[i+1],hd[i]=0;
        sort(w,w+n);
        for(int i=0;i<n;i++)
        {
            int l=lower_bound(w,w+n,pf[i+1])-w;
            hd[l][(i+j+1)%n]=1;
        }
        for(int i=0;i<m;i++)
        {
            int l=lower_bound(w,w+n,b[i])-w;
            tr[i][j]=0;
            if(l<n&&w[l]==b[i]) tr[i][j]=hd[l];
        }
    }
    for(int i=0;i<m;i++)
    {
        eq[i]=0;
        for(int j=0;j<n;j++) if(a[j]==b[i]) eq[i][j]=1;
    }
    for(int i=0;i<n*2;i++)
    {
        io=0;
        for(int j=0;j<n;j++) cv[j]=1;
        for(int k=0;k<i;k++) cv[k%n]=3-cv[k%n];
        int ts=0;
        for(int j=0;j<n;j++) ts+=cv[j],io[j]=cv[j]==1;
        if(ts%3!=m%3) continue;
//        cout<<"Tr "<<i<<' '<<ts<<endl;
        int st=i%n;
        ca[0]=0;
        ca[1]=0;
        ca[2]=0;
        for(int j=0;j<n;j++) pv[j+1]=pv[j]+cv[(j+i)%n];
        for(int j=n;j>=0;j--)
        {
            ca[pv[j]%3][(j+i)%n]=1;
            ok[(j+i)%n]=ca[(pv[j]+1)%3];
            ok[(j+i)%n][(j+i+1)%n]=0;
//            cout<<"P "<<j<<' '<<ok[j]<<endl;
        }
        dp[0][0]=0;
        dp[0][0][st]=1;
        for(int j=0;j<m;j++)
        {
            ls=(dp[j][0]|dp[j][1])&eq[j]&io;
//            cout<<"G "<<ls<<' '<<eq[j]<<' '<<io<<endl;
            ls<<=1;
            if(ls[n]) ls[0]=1,ls[n]=0;
            dp[j+1][1]=ls;
            dp[j+1][2]=ls;
            if(dp[j][0].any())
            {
                int fd=0;
                while(dp[j][0][(st+fd)%n]==0) fd++;
                fd=(fd+st)%n;
//                cout<<fd<<"  "<<ok[fd]<<' '<<tr[j][fd]<<endl;
                dp[j+1][0]=ok[fd]&tr[j][fd];
            }
            else dp[j+1][0]=0;
            if(dp[j][2].any())
            {
                int fd=0;
                while(dp[j][2][(st+fd)%n]==0) fd++;
                fd=(fd+st)%n;
                dp[j+1][2]|=ok[fd]&tr[j][fd];
            }
            if(j<m-1)
            {
                dp[j+1][0][st]=0;
                dp[j+1][1][st]=0;
                dp[j+1][2][st]=0;
            }
//            cout<<dp[j+1][0]<<endl;
//            cout<<dp[j+1][1]<<endl;
//            cout<<dp[j+1][2]<<endl;
//            cout<<endl;
        }
        if(dp[m][0][st]||dp[m][2][st])
        {
            deque<int> ag;
            int ci=m,cj=st,ct=dp[m][2][st]?2:0;
            while(ci)
            {
                bool fd=0;
                if(ct!=1)
                {
                    for(int j=0;j<n;j++) if(dp[ci-1][ct][j]&&ok[j][cj]&&tr[ci-1][j][cj])
                    {
                        fd=1;
                        ag.push_back((cj+n-j-1)%n+1);
                        ci--;
                        cj=j;
                        break;
                    }
                }
                if(!fd)
                {
                    ag.push_back(1);
                    ci--;
                    cj=(cj+n-1)%n;
                    if(dp[ci][0][cj]) ct=0;
                    else ct=1;
                }
            }
            reverse(ag.begin(),ag.end());
            cout<<"Yes\n";
            vector<int> op=cons(ag,n,m,i);
            for(int i:op) cout<<i<<' ';
            cout<<'\n';
            return;
        }
    }
    cout<<"No\n";
}
int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios_base::sync_with_stdio(0);
    int c,t;
    cin>>c>>t;
    while(t--) sl();
    return 0;
}/*1 1
7 2
6 6 3 7 1 4 5
0 4
*/
