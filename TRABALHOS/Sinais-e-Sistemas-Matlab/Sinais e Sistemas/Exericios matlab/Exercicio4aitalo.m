% sin(t), sin(t-1), sin(t+0.5)
clear;
t = -2*pi : 0.001 : 2*pi;
[N,M] = size(t);

for i = 1 : M
    y1(i) = sin(t(i));
    y2(i) = sin(t(i)-1);
    y3(i) = sin(t(i)+0.5);
end

subplot(3,1,1)
plot(t,y1);
title('sin(x)')
xlabel('x')
ylabel('y')

subplot(3,1,2)
plot(t,y2);
title('sin(x-1)')
xlabel('x')
ylabel('y')


subplot(3,1,3)
plot(t,y3);
title('sin( x + 0.5)')
xlabel('x')
ylabel('y')



