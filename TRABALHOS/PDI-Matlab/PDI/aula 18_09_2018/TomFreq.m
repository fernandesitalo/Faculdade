function [maxi,mini] = TomFreq(mat)

[L,C] = size(mat);

%inicializacao do vetor -> precisa ter alguma coisa nele antes de tudo
for i = 1 : 256
    freq(i) = 0;
end

offset = 1;

for i = 1 : L
    for j = 1 : C
        %incrementa frequencia do tom atual
        freq(mat(i,j)+offset) = freq(mat(i,j)+offset)+1; 
    end
end

qmaxi = -inf;
qmini = inf;

%pega o tom mais frequente e o tom menos frequente
for i = 1 : 256
    if qmaxi < freq(i)
        maxi = i;
        qmaxi = freq(i);
    end
    if qmini > freq(i)
        mini = i;
        qmini = freq(i);
    end
end

end