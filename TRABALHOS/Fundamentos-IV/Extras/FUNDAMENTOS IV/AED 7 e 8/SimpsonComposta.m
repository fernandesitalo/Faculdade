
function [Area] = SimpsonComposta(l,r,numeroIntervalos)  
 format long;
 parte1 = 0;
 parte2 = 0;
 H = (r-l)/numeroIntervalos; 
  
 for i = 1 : numeroIntervalos-1
    if ( mod(i,2) == 1 )
      parte1 = parte1 + f(l+i*H);
    else   
      parte2 = parte2 + f(l+i*H);
    endif
endfor
  Area = H/3 * ( f(l) + f(r) + 4*parte1  +  2*parte2);
endfunction


function [y] = f(x)
  y = 2*sin(2*sqrt(x));
endfunction
