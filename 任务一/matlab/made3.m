%% init 
% 单或双
circfit_num = 1;
n = 16;
a = 0.78;
l = 0.4;
% 电机细分度
dpi = 4;
% 轮间距
car_l = 0.155;
% 车轮半径
car_wheel_r = 0.032;
total_time = 32;
total_n = total_time*10+1;
% x和y的参数方程式
fun_x = @(t)-2*a*((l-cos(t))*cos(t)+(1-l));
fun_y = @(t)2*a*(l-cos(t))*sin(t);
t = linspace(0,total_time,total_n);
u = t*pi/(total_time);
% 所有点坐标以及x和y和rho(曲率)tan_theta(斜率)
plots = [xFunction(a,l,u);yFunction(a,l,u)];
% % % 防止x为0---未用到
% plots(1,1) = 0;
plots_x = plots(1,:);
plots_y = plots(2,:);
% % 以下未用到
% x 的一、二阶导
x_diff1 = xFunction(a,l,u,'n',1);
x_diff2 = xFunction(a,l,u,'n',2);
% y 的一、二阶导
y_diff1 = yFunction(a,l,u,'n',1);
y_diff2 = yFunction(a,l,u,'n',2);
rho =power(x_diff1.^2+y_diff1.^2,1.5)./...
(x_diff1.*y_diff2-y_diff1.*x_diff2);
tan_theta = -x_diff1./y_diff1;
%% draw 
test_figure=figure;
xlabel('x (m)')
ylabel('y (m)')
axis([-1.5 2 -0.5 2])
grid on
hold on
fplot(fun_x,fun_y,[0,pi],'--');
filename = 'data.xlsx';
% draw_arc([0,0],[10,10],[5,5],'c',[0,0,1]);
data = zeros(n,6);
for i = 1:n
    step = fix((total_n-1)/n);
    a_index = 1+(i-1)*step;
    b_index = 1+i*step;
    t_index = fix((a_index+b_index)/2);
    a_point = Point(plots(:,a_index),tan_theta(a_index),rho(a_index));
    b_point = Point(plots(:,b_index),tan_theta(b_index),rho(b_index));
    t_point = Point(plots(:,t_index),tan_theta(t_index),rho(t_index));
%   画点     
    plot(a_point.pos(1),a_point.pos(2),'*','Color',[0,1,0]);
    plot(b_point.pos(1),b_point.pos(2),'*','Color',[1,0,0]);
%   单圆弧拟合
    [o_pos,r] = circfit(a_point.pos,t_point.pos,b_point.pos);
    if circfit_num == 1 
        circle_theta1 = drawArc(a_point.pos,t_point.pos,o_pos,'c',[0,0,1]);
        circle_theta2 = drawArc(t_point.pos,b_point.pos,o_pos,'c',[0,0,1]);
        circle_theta = circle_theta1+circle_theta2;
    end
    
%% 计算结果
    %角速度
    circle_omega = circle_theta/(total_time/n); 
    %线速度 
    v1 = circle_omega*(r+car_l/2);
    v2 = circle_omega*(r-car_l/2);
    %对应的轮子转速(rad/s)
    rotate_speed1 = (v1*(total_time/n)/(2*pi*(1.8/dpi)...
        /360*car_wheel_r))/(total_time/n);
    rotate_speed2 = (v2*(total_time/n)/(2*pi*(1.8/dpi)...
        /360*car_wheel_r))/(total_time/n); 
    data(i,1) = o_pos(1);
    data(i,2) = o_pos(2);   
    data(i,3) = r;
    data(i,4) = circle_omega;
    data(i,5) = rotate_speed1;
    data(i,6) = rotate_speed2;
end
table = array2table(data,"VariableNames",["圆心x坐标(m)","圆心y坐标(m)",...
"圆半径(m)","角速度(m/s)","外轮转速(rad/s)","内轮转速(rad/s)"]);  
writetable(table,filename);
hold off
