

zebra = imread('Zebra.jpg');

zebraCinza = rgb2gray(zebra);

[L,C] = size(zebraCinza);
minimo = inf;
maximo = -inf;

for i = 1 : L
    for j = 1 : C
        novaZebra(i,j) = zebraCinza(i,j)*10;
        minimo = min(novaZebra(i,j));
        maximo = max(novaZebra(i,j));
    end
end

for i = 1 : L
    for j = 1 : C
        novaZebra(i,j) = 255 /(maximo-minimo) * novaZebra(i,j) - minimo; % Formula de normalizacao
    end
end

imshow(novaZebra);
        