#include"perm.h"
#include<vector>
#include<set>
using namespace std;
const int N=1e6+10;
int a[N],s1[N],s2[N],w0;
bool bz[N];
void init(int c,int t){;}
vector<int>perm(int n)
{
    vector<int>ans;
    ans.clear(),ans.resize(n);
    set<int>tt;
    tt.clear();
    s1[n-1]=n,w0=0;
    for(int i=0;i<n;i++) bz[i]=0,tt.insert(i);
    for(int i=n-2;i>=0;i--)
    {
        int sum=query(0,i);
        if(!sum){w0=i+1;break;}
        s1[i]=sum;
    }
    for(int i=w0;i>0;i--) s2[i]=query(i,n-1);
    s2[0]=n,ans[w0]=0,bz[w0]=1,tt.erase(w0);
    int l=w0,r=w0,nw=1;
    while(l!=0||r!=n-1)
    {
        if(s1[r]>nw)
        {
            while(l>=0)
            {
                l--;
                if(s2[l]>nw)
                {
                    ans[l]=nw++,bz[l]=1,tt.erase(l);
                    while(nw!=min(s2[l],s1[r]))
					{
						auto it=tt.lower_bound(l);
						ans[*it]=nw++,bz[*it]=1;
						tt.erase(it);
					}
                    break;
                }
            }
        }
        else
        {
            while(r<n)
            {
                r++;
                if(s1[r]>nw)
                {
                    ans[r]=nw++,bz[r]=1,tt.erase(r);
                    while(nw!=min(s2[l],s1[r]))
					{
						auto it=tt.lower_bound(l);
						ans[*it]=nw++,bz[*it]=1;
						tt.erase(it);
					}
                    break;
                }
            }
        }
    }
    for(int i=0;i<n;i++) if(!bz[i]) ans[i]=nw++;
    return ans;
}
