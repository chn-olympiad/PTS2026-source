#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
vector<pair<int,int>>kong;
int cc;
void init(int c, int t)
{
    cc=c;
}
int erfen(int l,int r)
{
    if(l==r)
        return l;
    int mid=(l+r)>>1;
    int t=query(l,mid);
    if(t)
        return erfen(l,mid);
    return erfen(mid+1,r);
}
std::vector<int> perm(int n)
{
    vector<int>vt(n,0);
    kong.clear();
    int g;
    if(cc==9||cc==10)
        g=0;
    else
        g=erfen(0,n-1);
    vt[g]=0;
    int l=g,r=g,now=1;
    while(l!=0||r!=n-1)
    {
        // cerr<<l<<" "<<r<<"\n";
        if(l==0)
        {
            int newr,ans=0;
           if(cc>=11&&cc<=12)
           {
               int lt=r,rt=n;
               while(lt+1!=rt)
               {
                   int mid=(lt+rt)>>1;
                   int g=query(l,mid);
                   
                   if(g>now)
                    rt=mid,ans=g;
                else
                    lt=mid;
               }
               newr=rt;
           }
           else
           {
                for(int i=r+1;i<n;i++)
                {
                    int g=query(l,i);
                    if(g>now)
                    {
                        newr=i;
                        ans=g;
                        break;
                    }
                }
            }
              vt[newr]=now;
              if(r+1!=newr)
                kong.push_back({r+1,newr-1});
                r=newr;
                now++;
                int len=kong.size()-1;
                for(int i=len;i>=0&&now!=ans;i--)
                {
                    auto v=kong[i];
                    if(v.second-v.first+1>ans-now)
                    {
                        while(now!=ans)
                        {
                            vt[kong[i].first++]=now++;
                        }
                    }else
                    if(v.second-v.first+1==ans-now)
                    {
                        while(now!=ans)
                        {
                            vt[kong[i].first++]=now++;
                        }
                        kong.pop_back();
                    }else
                    {
                        while(kong[i].first<=kong[i].second)
                        {
                             vt[kong[i].first++]=now++;
                        }
                        kong.pop_back();
                    }
                }
        }else
        if(r==n-1)
        {
            int newl;
            int ans=0;
           if(cc>=11&&cc<=12)
           {
               int lt=-1,rt=l;
               while(lt+1!=rt)
               {
                   int mid=(lt+rt)>>1;
                   int g=query(mid,r);
                   
                   if(g>now)
                    lt=mid,ans=g;
                else
                    rt=mid;
               }
               newl=lt;
           }else
           {
                for(int i=l-1;i>=0;i--)
                {
                    int g=query(i,r);
                    if(g>now)
                    {
                        newl=i;
                        ans=g;
                        break;
                    }
                }
           }
            vt[newl]=now;
            if(newl+1!=l)
                kong.push_back({newl+1,l-1});
                l=newl;
                now++;
                int len=kong.size()-1;
                for(int i=len;i>=0&&now!=ans;i--)
                {
                    auto v=kong[i];
                    if(v.second-v.first+1>ans-now)
                    {
                        while(now!=ans)
                        {
                            vt[kong[i].first++]=now++;
                        }
                    }else
                    if(v.second-v.first+1==ans-now)
                    {
                        while(now!=ans)
                        {
                            vt[kong[i].first++]=now++;
                        }
                        kong.pop_back();
                    }else
                    {
                        while(kong[i].first<=kong[i].second)
                        {
                             vt[kong[i].first++]=now++;
                        }
                        kong.pop_back();
                    }
                }
        }else
        {
            int g=query(0,r);
            if(g>now)
            {
                int newl;
            int ans=0;
            if(cc>=11&&cc<=12)
           {
               int lt=-1,rt=l;
               while(lt+1!=rt)
               {
                   int mid=(lt+rt)>>1;
                   int g=query(mid,r);
                   
                   if(g>now)
                    lt=mid,ans=g;
                else
                    rt=mid;
               }
               newl=lt;
           }else
           {
                for(int i=l-1;i>=0;i--)
                {
                    int g=query(i,r);
                    if(g>now)
                    {
                        newl=i;
                        ans=g;
                        break;
                    }
                }
           }
            vt[newl]=now;
            if(newl+1!=l)
                kong.push_back({newl+1,l-1});
                l=newl;
                now++;
                int len=kong.size()-1;
                for(int i=len;i>=0&&now!=ans;i--)
                {
                    auto v=kong[i];
                    if(v.second-v.first+1>ans-now)
                    {
                        while(now!=ans)
                        {
                            vt[kong[i].first++]=now++;
                        }
                    }else
                    if(v.second-v.first+1==ans-now)
                    {
                        while(now!=ans)
                        {
                            vt[kong[i].first++]=now++;
                        }
                        kong.pop_back();
                    }else
                    {
                        while(kong[i].first<=kong[i].second)
                        {
                             vt[kong[i].first++]=now++;
                        }
                        kong.pop_back();
                    }
                }
            }else
            {
                int newr,ans=0;
            if(cc>=11&&cc<=12)
           {
               int lt=r,rt=n;
               while(lt+1!=rt)
               {
                   int mid=(lt+rt)>>1;
                   int g=query(l,mid);
                   
                   if(g>now)
                    rt=mid,ans=g;
                else
                    lt=mid;
               }
               newr=rt;
           }
           else
           {
                for(int i=r+1;i<n;i++)
                {
                    int g=query(l,i);
                    if(g>now)
                    {
                        newr=i;
                        ans=g;
                        break;
                    }
                }
            }
              vt[newr]=now;
              if(r+1!=newr)
                kong.push_back({r+1,newr-1});
                r=newr;
                now++;
                int len=kong.size()-1;
                for(int i=len;i>=0&&now!=ans;i--)
                {
                    auto v=kong[i];
                    if(v.second-v.first+1>ans-now)
                    {
                        while(now!=ans)
                        {
                            vt[kong[i].first++]=now++;
                        }
                    }else
                    if(v.second-v.first+1==ans-now)
                    {
                        while(now!=ans)
                        {
                            vt[kong[i].first++]=now++;
                        }
                        kong.pop_back();
                    }else
                    {
                        while(kong[i].first<=kong[i].second)
                        {
                             vt[kong[i].first++]=now++;
                        }
                        kong.pop_back();
                    }
                }
            }
        }
    }
    
    return vt;
}