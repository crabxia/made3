classdef Point
    %POS 此处显示有关此类的摘要
    %   此处显示详细说明
    properties
        pos #点的位置，包含x和y坐标的向量
        tan_theta
        rho
    end
    
    methods
        function obj = Point(inputArg1,inputArg2,inputArg3)
            %Point 构造此类的实例
            %   此处显示详细说明
            obj.pos = inputArg1;
            obj.tan_theta = inputArg2;
            obj.rho = inputArg3;
        end
    end
end

