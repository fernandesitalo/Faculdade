function [x] = MetodoNewton(iteracoes,x)
	
	for i = 1 : iteracoes
		b = [f1(x) ; f2(x)];
		x = x + inv(J(x))* -b ;
	end
end


function mat = J(x)
	x1 = x(1,1);
	x2 = x(2,1);
	a = 2*x1 + sin(x1*x2)*x2;
	b = sin(x1*x2)*x1;
	c = 2*sin(x1);
	d = cos(x2);
	mat = [a b ; c d];
end


% 	| f1(x,y) = 0 |
%	| f2(x,y) = 0 |
%	
%	J = jacobiana = | f1'(x,y)/x  f1'(x,y)/y | derivada parcial em relacao a 'x' e a 'y'
%					| f2'(x,y)/x  f2'(x,y)/y |
%	
%	A cada passo da iteracao : Ax - b = 0 -> x = inv(A)*-b
%


% funcao normal 
function y = f1(x)
	x1 = x(1,1);
	x2 = x(2,1);
	y = x1*x1 - cos(x1*x2) - 1;
end

function y = f2(x)
	x1 = x(1,1);
	x2 = x(2,1);
	y = sin(x2) - 2*cos(x1);
end
