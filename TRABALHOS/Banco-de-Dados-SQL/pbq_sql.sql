-- 1
SELECT codigoLoja, nomeLoja, enderecoLoja
FROM tab_lojas
ORDER BY codigoLoja;


-- 2
SELECT codigoTitulo, nomeTitulo, anoTitulo
FROM tab_titulos_video
  INNER JOIN tab_titulos_categorias
    ON codigoTitulo = titulo
WHERE categoria = 'L'
  AND data_ini_vigencia <= NOW()::DATE
  AND data_fim_vigencia >= NOW()::DATE
ORDER BY anoTitulo, nomeTitulo;


-- 3
SELECT codigoCliente, nomeCliente
FROM tab_clientes
  INNER JOIN tab_transacoes_locadora
    ON codigoCliente = clienteTransacao
  INNER JOIN tab_locacoes loc
    ON numeroTransacao = loc.transacaoLocacao
  INNER JOIN tab_itens_locacoes item_loc
    ON loc.transacaoLocacao = item_loc.transacaoLocacao
  INNER JOIN tab_copias_video
    ON numeroCopia = copiaLocada
  INNER JOIN tab_filmes
    ON tituloCopia = tituloFilme
  INNER JOIN tab_shows
    ON tituloCopia = tituloShow
ORDER BY codigoCliente;


-- 4
SELECT nomeTitulo, anoTitulo, generoFilme, diretor, ator
FROM tab_titulos_video
  INNER JOIN tab_filmes AS f
    ON codigoTitulo = f.tituloFilme
  INNER JOIN tab_diretores_filmes AS d
    ON f.tituloFilme = d.tituloFilme
  INNER JOIN tab_atores_filmes AS a
    ON f.tituloFilme = a.tituloFilme
WHERE generoFilme = 'C'
ORDER BY anoTitulo DESC, nomeTitulo ASC;


-- 5
SELECT nomeTitulo, anoTitulo, numeroCopia, nomeLoja
FROM tab_copias_video
  INNER JOIN tab_titulos_video
    ON tituloCopia = codigoTitulo
  INNER JOIN tab_lojas
    ON lojaCopia = codigoLoja
ORDER BY nomeLoja, nomeTitulo;


-- 6
SELECT copiaLocada, nomeTitulo, nomeCliente, dataPrevistaDevolucaoItem,
                               (NOW()::DATE - dataPrevistaDevolucaoItem) AS "Dias atraso"
FROM tab_itens_locacoes
  INNER JOIN tab_transacoes_locadora
    ON transacaoLocacao = numeroTransacao
  INNER JOIN tab_copias_video
    ON copiaLocada = numeroCopia
  INNER JOIN tab_titulos_video
    ON tituloCopia = codigoTitulo
  INNER JOIN tab_clientes
    ON codigoCliente = clienteTransacao
WHERE dataRealDevolucaoItem IS NULL
  AND dataPrevistaDevolucaoItem < NOW()::DATE
  AND situacaoCopia = 'LOC'
ORDER BY "Dias atraso", copiaLocada;


-- 7
SELECT nomeCliente, COUNT(*) AS "Qtd locações"
FROM tab_clientes
  INNER JOIN tab_transacoes_locadora
    ON codigoCliente = clienteTransacao
  INNER JOIN tab_locacoes
    ON transacaoLocacao = numeroTransacao
WHERE EXTRACT(YEAR FROM dataTransacao) = 2015
GROUP BY codigoCliente
HAVING COUNT(*) > 20
ORDER BY "Qtd locações" DESC, nomeCliente ASC;


-- 8
SELECT nomeCliente, transacaoLocacao, devolucoes.atendenteTransacao, copiaLocada,
                     devolucoes.dataTransacao, valorLocacaoItem, valorMultaDanosDevolItem
FROM tab_itens_locacoes
  INNER JOIN tab_transacoes_locadora locacoes
    ON transacaoLocacao = locacoes.numeroTransacao
  INNER JOIN tab_transacoes_locadora devolucoes
    ON transacaoDevolucao = devolucoes.numeroTransacao
  INNER JOIN tab_clientes
    ON codigoCliente = clienteTransacao
WHERE valorMultaDanosDevolItem IS NOT NULL
ORDER BY nomeCliente, copiaLocada;


-- 9
SELECT cliente.codigoCliente, nomeCliente, telefoneCliente
FROM tab_clientes AS cliente
  INNER JOIN tab_telefones_clientes AS fone
    ON cliente.codigoCliente = fone.codigoCliente
  INNER JOIN tab_transacoes_locadora
    ON cliente.codigoCliente = clienteTransacao
  INNER JOIN tab_itens_locacoes
    ON transacaoLocacao = numeroTransacao
  INNER JOIN tab_copias_video
    ON numeroCopia = copiaLocada
WHERE tituloCopia NOT IN
    (SELECT tituloShow
     FROM tab_shows)
ORDER BY nomeCliente;


-- 10
SELECT reserva.transacaoReserva, copiaReservada, clienteTransacao, nomeTitulo
FROM tab_reservas AS reserva
  INNER JOIN tab_itens_reservas AS item                   -- pega itens
    ON reserva.transacaoReserva = item.transacaoReserva
  INNER JOIN tab_transacoes_locadora                      -- pega clientes
    ON numeroTransacao = reserva.transacaoReserva
  INNER JOIN tab_copias_video                             -- pega código do título
    ON copiaReservada = numeroCopia
  INNER JOIN tab_filmes                                   -- somente filmes
    ON tituloFilme = tituloCopia
  INNER JOIN tab_titulos_video                            -- pega nome do filme
    ON codigoTitulo = tituloFilme
WHERE reserva.transacaoReserva NOT IN                     -- só o que não foi locado
    (SELECT transacaoLocacao
     FROM tab_locacoes);
