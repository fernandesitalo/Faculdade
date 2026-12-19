%cos(t),cos(1.5*t),cos(2*t)

clear;
t = -2*pi : 0.001 : 2*pi;
[N,M] = size(t);

for i = 1 : M
    y1(i) = cos(t(i));
    y2(i) = cos(t(i)*1.5);
    y3(i) = cos(t(i)*2.0);
end

subplot(3,1,1)
plot(t,y1);
title('cos( x )')
xlabel('x')
ylabel('y')

subplot(3,1,2)
plot(t,y2);
title('cos(x * 1.5)')
xlabel('x')
ylabel('y')


subplot(3,1,3)
plot(t,y3);
title('sin( x * 2.0 )')
xlabel('x')
ylabel('y')



