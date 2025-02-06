function y_for_t=yFunction(a,l,t,varargin)
    param = inputParser;           
    param.addParameter('n',0);      
    param.parse(varargin{:});      
    syms T;
    y = 2*a*(l-cos(T))*sin(T);
    y = diff(y,T,param.Results.n);
    y = subs(y,T,t);
    y_for_t = eval(y);
end
