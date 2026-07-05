#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N=3e4+7;
int C,T,tot,cnt,mina,l,r; //l,r表示已确定的范围,mina表示还未找到的最小非负整数
pair<int,int> a[N]; //i是否出现，出现的位置
void init(int c,int t)
{
    C=c;
    T=t;
}
// int query(int l,int r)
// {
//     cout << "query: " << l << " " << r << " = ";
//     int ans;
//     cin >> ans;
//     return ans;
// }
// void outputans(vector<int> ans)
// {
//     for(int i=0;i<ans.size();i++) printf("%d ",ans[i]);
// }
std::vector<int> perm(int n)
{
    int i,j,k;
    tot++;
    cnt=mina=0;
    l=INT_MAX;
    r=INT_MIN;
    vector<int> ans(n);
    if(C==11||C==12)
    {
        int templ=0,tempr=n-1,mid;
        while(templ+1<tempr)
        {
            mid=(templ+tempr)>>1;
            if(query(0,mid)>0) tempr=mid;
            else templ=mid;
        }
        // cout << tempr << endl;
        mina=1;
        ans[tempr]=0;
        l=r=tempr;
        while(l>0&&r<n-1)
        {
            if(query(l-1,r)==mina)
            {
                ans[r+1]=mina;
                r++;
            }
            else
            {
                ans[l-1]=mina;
                l--;
            }
            mina++;
        }
        if(l==0)
        {
            for(i=r+1;i<=n-1;i++) ans[i]=mina,mina++;
        }
        else
        {
            for(i=l-1;i>=0;i--) ans[i]=mina,mina++;
        }
        return ans;
    }
    ans[0]=query(1,n-1);
    ans[n-1]=query(0,n-2);
    a[ans[0]]={tot,0};
    a[ans[n-1]]={tot,n-1};
    cnt=2;
    while(cnt<n&&(l>0||r<n-1))
    {
        bool bz=true;
        int templ,tempr,mid,temp,temp1;
        while(bz)
        {
            bz=false;
            while(a[mina].first==tot)
            {
                l=min(l,a[mina].second);
                r=max(r,a[mina].second);
                mina++;
            }
            // cout << "l=" << l << " r=" << r << " mina=" << mina << endl;
            if(cnt!=2)
            {
                temp1=query(l,r);
                for(i=l;mina<temp1;i++)
                {
                    if(ans[i]==0&&a[0].second!=i)
                    {
                        bz=true;
                        ans[i]=mina;
                        a[mina]={tot,ans[i]};
                        mina++;
                    }
                }
            }
        }
        if(mina!=0&&r<n-2&&query(l,n-1)>mina)
        {
            templ=r,tempr=n-1;
            while(templ+1<tempr) //确定mina所在位置
            {
                mid=(templ+tempr)>>1;
                temp=query(l,mid);
                if(temp>mina) tempr=mid,temp1=temp;
                else templ=mid;
            }
            // cout << tempr << " -> " << mina << endl;
            a[mina]={tot,tempr};
            ans[tempr]=mina;
            cnt++;
            // for(i=l+1,j=mina+1;j<temp1;i++)
            // {
            //     // cout << i << " " << j << endl;
            //     if(ans[i]!=0||a[0].second==i) continue;
            //     a[j]={tot,i};
            //     // cout << i << " -> " << j << endl;
            //     ans[i]=j;
            //     cnt++;
            //     j++;
            // }
        }
        else if(mina!=0&&l>1)
        {
            templ=0,tempr=l;
            while(templ+1<tempr)
            {
                mid=(templ+tempr)>>1;
                temp=query(mid,r);
                if(temp>mina) templ=mid,temp1=temp;
                else tempr=mid;
            }
            // cout << templ << " -> " << mina << endl;
            a[mina]={tot,templ};
            ans[templ]=mina;
            cnt++;
            // for(i=templ+1,j=mina+1;j<temp1;i++)
            // {
            //     // cout << i << " " << j << endl;
            //     if(ans[i]!=0||a[0].second==i) continue;
            //     // cout << i << " -> " << j << endl;
            //     a[j]={tot,i};
            //     ans[i]=j;
            //     cnt++;
            //     j++;
            // }
        }
        else if(mina==0) //查找零的位置
        {
            templ=0,tempr=n-1;
            while(templ+1<tempr)
            {
                mid=(templ+tempr)>>1;
                if(query(0,mid)>0) tempr=mid;
                else templ=mid;
            }
            ans[tempr]=0;
            // cout << tempr << " -> " << 0 << endl;
            a[0]={tot,tempr};
            l=r=tempr;
            cnt++;
        }
        else
        {
            for(i=0;i<n;i++)
            {
                if(ans[i]==0&&a[0].second!=i)
                {
                    ans[i]=mina;
                    a[mina].first=tot;
                    // cout << i << " ->" << mina << endl;
                    while(a[mina].first==tot)
                    {
                        l=min(l,a[mina].second);
                        r=max(r,a[mina].second);
                        mina++;
                        cnt++;
                    }
                }
            }
        }
    }
    // outputans(ans);
    return ans;
}
// int main()
// {
//     cin >> C >> T;
//     init(C,T);
//     int n;
//     while(T--)
//     {
//         cin >> n;
//         outputans(perm(n));
//     }
//     return 0;
// }