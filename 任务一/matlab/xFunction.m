function x_for_t=xFunction(a,l,t,varargin)
    param = inputParser;           
    param.addParameter('n',0);      
    param.parse(varargin{:});      
    syms T;
    x = -2*a*((l-cos(T))*cos(T)+(1-l));
    x = diff(x,T,param.Results.n);
    x = subs(x,T,t);
    x_for_t = eval(x);
end
