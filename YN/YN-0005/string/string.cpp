#include<iostream>
#include<cstring>
#include<algorithm>
#include<queue>
#include<unordered_map>

using namespace std;

const int N=210;

int C,T,n,k;
int add[N];
string str,ans;

bool check(string a,string b)
{
    // cout<<a<<' '<<b<<endl<<endl;
    for(int i=0;i<a.size()&&i<b.size();i++)
        if(a[i]>b[i])return 0;
        else if(a[i]<b[i])return 1;
    if(a.size()<b.size())return 1;
    return 0;
}

int init(string s)
{
    int cnt=0;
    for(int i=0;i<s.size();i++)
    {
        for(int j=1;i+j<=s.size();j++)
        {
            if(check(s.substr(i,j),s))cnt++;
            else break;
        }
    }
    return cnt;
}

bool bfs()
{
    queue<pair<string,int>> q;
    unordered_map<string,int>umap;
    q.push({str,init(str)});
    while(!q.empty())
    {
        string s=q.front().first;
        int cnt=q.front().second;
        q.pop();
        // cout<<s<<' ';
        if(s.size()>15)return 0;
        //0+s
        int tmp=cnt;
        string t="0"+s;
        // cout<<t<<' '<<(umap.find(t)==umap.end())<<endl;
        if(umap.find(t)==umap.end())
        {
            umap[t]=1;
            // cout<<s<<':'<<t<<' ';
            for(int i=1;i<=t.size();i++)
                if(check(t.substr(0,i),str))tmp++;
                else break;
            // cout<<endl;
            if(tmp==k)
            {
                ans=t;
                return 1;
            }
            if(tmp<k)q.push({t,tmp});
        }
        //1+s
        // cout<<s<<':'<<t<<' ';
        tmp=cnt,t="1"+s;
        // cout<<t<<' '<<(umap.find(t)==umap.end())<<endl;
        if(umap.find(t)==umap.end())
        {
            umap[t]=1;
            // cout<<s<<':'<<t<<' ';
            for(int i=1;i<=t.size();i++)
                if(check(t.substr(0,i),str))tmp++;
                else break;
            // cout<<endl;
            if(tmp==k)
            {
                ans=t;
                return 1;
            }
            if(tmp<k)q.push({t,tmp});
        }
        //s+0
        // cout<<s<<':'<<t<<' ';
        tmp=cnt,t=s+"0";
        // cout<<t<<' '<<(umap.find(t)==umap.end())<<endl;
        if(umap.find(t)==umap.end())
        {
            umap[t]=1;
            // cout<<s<<':'<<t<<' ';
            for(int i=1;i<=t.size();i++)
                if(check(t.substr(t.size()-i,i),str))tmp++;
                else break;
            // cout<<endl;
            if(tmp==k)
            {
                ans=t;
                return 1;
            }
            if(tmp<k)q.push({t,tmp});
        }
        //s+1
        // cout<<s<<':'<<t<<' ';
        tmp=cnt,t=s+"1";
        // cout<<t<<' '<<(umap.find(t)==umap.end())<<endl;
        if(umap.find(t)==umap.end())
        {
            umap[t]=1;
            // cout<<s<<':'<<t<<' ';
            for(int i=1;i<=t.size();i++)
                if(check(t.substr(t.size()-i,i),str))tmp++;
                else break;
            // cout<<endl;
            if(tmp==k)
            {
                ans=t;
                return 1;
            }
            if(tmp<k)q.push({t,tmp});
        }
        
    }
    return 0;
    // cout<<s<<'-'<<cnt<<endl;
    // bool res=0;
    // if(cnt>k)return 0;
    // if(s.size()>15)return 0;
    // if(cnt==k)
    // {
    //     if(s.size()<ans.size()||ans=="")ans=s;
    //     return 1;
    // }
    // //0+s
    // int tmp=cnt;
    // string t="0"+s;
    // cout<<s<<':'<<t<<' ';
    // for(int i=1;i<=t.size();i++)
    //     if(check(t.substr(0,i),str))tmp++;
    //     else break;
    // cout<<endl;
    // res|=dfs(t,tmp);
    // //1+s
    // cout<<s<<':'<<t<<' ';
    // tmp=cnt,t="1"+s;
    // for(int i=1;i<=t.size();i++)
    // {
    //     cout<<t.substr(0,i)<<' ';
    //     if(check(t.substr(0,i),str))tmp++;
    //     else break;
    // }
    // cout<<endl;
    // res|=dfs(t,tmp);
    // //s+0
    // cout<<s<<':'<<t<<' ';
    // tmp=cnt,t=s+"0";
    // for(int i=1;i<=t.size();i++)
    //     if(check(t.substr(t.size()-i,i),str))tmp++;
    //     else break;
    // cout<<endl;
    // res|=dfs(t,tmp);
    // //s+1
    // cout<<s<<':'<<t<<' ';
    // tmp=cnt,t=s+"1";
    // for(int i=1;i<=t.size();i++)
    //     if(check(t.substr(t.size()-i,i),str))tmp++;
    //     else break;
    // cout<<endl;
    // res|=dfs(t,tmp);
    // return res;
}

int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>C>>T;
    if(C>=4&&C<=9)for(int i=1;i<N;i++)add[i]=add[i-1]+i;
    while(T--)
    {
        ans="";
        // cout<<T<<endl;
        cin>>n>>k>>str;
        // cout<<str<<endl;
        if(C>=1&&C<=3)
        {
            if(bfs())cout<<ans<<'\n';
            else cout<<"Impossible\n";
        }
        if(C>=4&&C<=6)
        {
            if(k<add[n-1]+n-1)cout<<"Impossible\n";
            else if(k==add[n-1]+n-1)cout<<str<<'\n';
            else
            {
                cout<<str;
                k-=add[n-1]+n-1;
                while(k>n-1)
                {
                    k-=n-1;
                    cout<<0;
                }
                while(k>0)
                {
                    for(int j=1;j<N;j++)
                    {
                        if(add[j]>k)
                        {
                            j--;
                            k-=add[j];
                            cout<<1;
                            for(int x=1;x<=j;x++)cout<<0;
                            break;
                        }
                    }
                }
                cout<<'\n';
            }
        }
        if(C>=7&&C<=9)
        {
            if(k<add[n-1]+n-1)cout<<"Impossible\n";
            else if(k==add[n-1]+n-1)cout<<str<<'\n';
            else
            {
                bool flag=0;
                k-=add[n-1]+n-1;
                for(int j=1;j<N;j++)
                {
                    if(add[j]>k)
                    {
                        j--;
                        k-=add[j];
                        for(int x=1;x<=j;x++)cout<<0;
                        break;
                    }
                }
                cout<<str;
                while(k>n-1&&n>1)
                {
                    k-=n-1;
                    cout<<1;
                }
                while(k>0)
                {
                    for(int j=1;j<N;j++)
                    {
                        if(add[j]>k)
                        {
                            j--;
                            k-=add[j];
                            for(int x=1;x<=j;x++)cout<<flag;
                            break;
                        }
                    }
                    flag=!flag;
                }
                cout<<'\n';
            }
        }
    }
    // string s1;
    // cin>>str>>s1;
    // int tmp=0;
    // for(int i=1;i<=s1.size();i++)
    //     if(check(s1.substr(0,i),str))tmp++;
    //     else break;
    // cout<<tmp;
    // cout<<endl;
    return 0;
}