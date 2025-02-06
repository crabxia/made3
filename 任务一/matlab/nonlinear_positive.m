function [c,ceq] = nonlinear_positive(x,a_pos,b_pos)
      o1_pos = [x(1),x(2)];
      o2_pos = [x(3),x(4)];
      c = [];
      ceq=norm(a_pos-o1_pos)+norm(o2_pos-o1_pos)-...
           norm(b_pos-o2_pos);
end

