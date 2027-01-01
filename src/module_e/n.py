from functools import reduce
def distributeCookies( cookies: list[int], k: int) -> int:

        n = len(cookies)   
        sol = []
        children = [0 for _ in range(k)]
        def backtrack(children,index): 
            if n==index:
                sol.append(children.copy())
                return
            for i in range(0,k):
                children[i]+=cookies[index]
                backtrack(children,index+1)
                children[i]-=cookies[index]

        backtrack(children,0)
        sol.sort(key=lambda arr: max(arr))   # or just key=max
        return max(sol[0])
print(distributeCookies([6,1,3,2,2,4,1,2],3))