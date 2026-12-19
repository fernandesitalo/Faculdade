function fig = negativa(mat)

[L,C] = size(mat); %size

% formula de negativar imagem : negativa = 255 - imagem;

for i = 1 : L 
    for j = 1 : C
        fig(i,j) = 255.0-mat(i,j); 
    end
end

% na janela de comandos
%   image = imread('image.jpg');
%   imagepb = rgb2gray(image);
%   imageNeg = negativa(imagepb);

