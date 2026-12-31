class DisjointSet{
   

public:
 vector<int>parent,size;
    DisjointSet(int n){
        parent.resize(n+1);
        size.resize(n+1);

        for(int i=0;i<n;i++){
            parent[i]=i;
            size[i]=1;
        }
    }

    int findUPar(int node){
        if(node==parent[node]){
            return node;
        }
        return parent[node]=findUPar(parent[node]);
    }

    void UnionBySize(int u,int v){
        int ulp_u=findUPar(u);
        int ulp_v=findUPar(v);

        if(ulp_u==ulp_v)return;

        if(size[ulp_u]<size[ulp_v]){
            parent[ulp_u]=ulp_v;
            size[ulp_v]+=size[ulp_u];
        }

        else{
             parent[ulp_v]=ulp_u;
            size[ulp_u]+=size[ulp_v];
        }
    }
};




class Solution {
    private:
bool isvalid(int newrow,int newcol,int n){

    return newrow>=0 && newrow<n && newcol>=0 && newcol<n;
}
public:
    int largestIsland(vector<vector<int>>& grid) {
        int n=grid.size();
        DisjointSet ds(n*n);

        //step 1

        for(int row=0;row<n;row++){
            for(int col=0;col<n;col++){
                if(grid[row][col]==0)continue;
                int delrow[]={-1,0,1,0};
                int delcol[]={0,-1,0,1};
                for(int i=0;i<4;i++){
                    int newrow=row+delrow[i];
                    int newcol=col+delcol[i];

                    if(isvalid(newrow,newcol,n) && grid[newrow][newcol]==1){
                        int nodeno=row*n+col;
                        int adjnodeno=newrow*n+newcol;
                        ds.UnionBySize(nodeno,adjnodeno);
                    }
                }
            }
        }
//step2
        int maxi=0;
        for(int row=0;row<n;row++){
            for(int col=0;col<n;col++){
                if(grid[row][col]==1){
                    continue;

                }
                int delrow[]={-1,0,1,0};
                int delcol[]={0,1,0,-1};

                set<int>components;
                for(int i=0;i<4;i++){

                int newrow=row+delrow[i];
                int newcol=col+delcol[i];
                if(isvalid(newrow,newcol,n)){
                    if(grid[newrow][newcol]==1){
                         components.insert(ds.findUPar(newrow*n+newcol));
                    }
                }

                }
                int sizetotal=0;
                for(auto it:components){
                    sizetotal+=ds.size[it];
                }
                maxi=max(maxi,sizetotal+1);
            }
        }
        for(int cellno=0;cellno<n*n;cellno++){
            maxi=max(maxi,ds.size[ds.findUPar(cellno)]);
        }
        return maxi;

    }
};