function   theta_diff = drawArc(pos_a,pos_b,pos_o,varargin)
%     start---pos_a end---pos_b center---pos_o 
        param = inputParser;           
        param.addParameter('c',[0,0,1]);      
        param.parse(varargin{:}); 
      theta_start =atan2(pos_a(2)-pos_o(2),pos_a(1)-pos_o(1));
      theta_end =atan2(pos_b(2)-pos_o(2),pos_b(1)-pos_o(1));
%       disp([theta_start,theta_end]);
      r_o = norm(pos_a-pos_o);
      if(theta_start > theta_end)
          temp = theta_start;
          theta_start =theta_end;
          theta_end = temp;
      end
      if(  theta_end - theta_start > pi)
          theta_end = theta_end - 2*pi;
          temp = theta_start;
          theta_start =theta_end;
          theta_end = temp;
      end
      theta_diff= theta_end - theta_start;
      theta=linspace(theta_start,theta_end,100);
      arc_x =  pos_o(1)+cos(theta).*r_o;
      arc_y =  pos_o(2)+sin(theta).*r_o;
      plot(arc_x,arc_y,'Color',param.Results.c);
end

