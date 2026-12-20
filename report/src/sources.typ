#let sources = (
  ("Nocedal J., Wright S. J. Numerical Optimization. — New York : Springer, 1999.", "10.1007/b98874"),
  ("Witzgall C. Fibonacci Search with Arbitrary First Evaluation. — Boeing Scientific Research Laboratories, 1969. — Mathematical Note 625.", ""),
  ("Rudin W. Principles of Mathematical Analysis. — 3rd ed. — New York : McGraw-Hill, 1976. — 342 p. — ISBN 0-07-085613-3.", ""),
  ("Armijo L. Minimization of functions having Lipschitz continuous first partial derivatives // Pacific Journal of Mathematics. — 1966. — Vol. 16, no. 1. — P. 1–3.", "10.2140/pjm.1966.16.1"),
  ("Grippo L., Lampariello F., Lucidi S. A nonmonotone line search technique for Newton’s method // SIAM Journal on Numerical Analysis. — 1986. — Vol. 23, no. 4. — P. 707–716.", "10.1137/0723046"),
  ("Zhang H., Hager W. W. A nonmonotone line search technique and its application to unconstrained optimization // SIAM Journal on Optimization. — 2004. — Vol. 14, no. 4. — P. 1043–1056.", "10.1137/S1052623403428208"),
  ("Grapiglia G. N., Sachs E. W. On the worst-case evaluation complexity of non-monotone line search algorithms // Computational Optimization and Applications. — 2017. — Vol. 68, no. 3. — P. 555–577.", "10.1007/s10589-017-9928-3"),
  ("Wolfe P. Convergence conditions for ascent methods // SIAM Review. — 1969. — Vol. 11, no. 2. — P. 226–235.", "10.1137/1011036"),
  ("Powell M. J. D. Some global convergence properties of a variable metric algorithm for minimization without exact line searches // Nonlinear Programming / ed. by R. W. Cottle, C. E. Lemke. — Providence : American Mathematical Society, 1976. — SIAM-AMS Proceedings. — Vol. 9. — P. 53–72.", ""),
  ("Overholt K. J. An instability in the Fibonacci and golden section search methods // BIT. — 1965. — Vol. 5, no. 4. — P. 284–286.", ""),
  ("Hauser R. Line Search Methods for Unconstrained Optimisation. Lecture 8, Numerical Linear Algebra and Optimisation. — Oxford University Computing Laboratory, 2007. — 26 slides.", ""),
  ("Shi Z., Wang S. Modified nonmonotone Armijo line search for descent method // Numerical Algorithms. — 2011. — Vol. 57, no. 1. — P. 1–25.", "10.1007/s11075-010-9408-7"),
  ("Wan Z., Huang S., Zheng X. D. New cautious BFGS algorithm based on modified Armijo-type line search // Journal of Inequalities and Applications. — 2012. — Art. 241.", "10.1186/1029-242X-2012-241"),
  ("Wan Z., Chen Y., Zheng X. D. Solution method of optimisation problem based on a modified Armijo-type line search // International Journal of Computational Science and Engineering. — 2015. — Vol. 11, no. 3. — P. 322–329.", "10.1504/IJCSE.2015.072643"),
  ("Zhang L., Zhou W., Li D. Global convergence of a modified Fletcher–Reeves conjugate gradient method with Armijo-type line search // Numerische Mathematik. — 2006. — Vol. 104, no. 4. — P. 561–572.", "10.1007/s00211-006-0028-z"),
  ("Boyd S., Vandenberghe L. Convex Optimization. — Cambridge : Cambridge University Press, 2004. — 716 p.", "10.1017/CBO9780511804441"),
  ("Amini K., Ahookhosh M., Nosratipour H. An inexact line search approach using modified nonmonotone strategy for unconstrained optimization // Numerical Algorithms. — 2014. — Vol. 66, no. 1. — P. 49–78.", "10.1007/s11075-013-9723-x"),
  ("Yu Z., Pu D. A new nonmonotone line search technique for unconstrained optimization // Journal of Computational and Applied Mathematics. — 2008. — Vol. 219, no. 1. — P. 134–144.", "10.1016/j.cam.2007.07.008"),
  ("Shi Z.-J., Shen J. Convergence of nonmonotone line search method // Journal of Computational and Applied Mathematics. — 2006. — Vol. 193, no. 2. — P. 397–412.", "10.1016/j.cam.2005.06.033"),
  ("Huang S., Wan Z., Chen X. A new nonmonotone line search technique for unconstrained optimization // Numerical Algorithms. — 2015. — Vol. 68, no. 4. — P. 671–689.", "10.1007/s11075-014-9866-4"),
  ("Ahookhosh M., Amini K., Bahrami S. A class of nonmonotone Armijo-type line search method for unconstrained optimization // Optimization. — 2012. — Vol. 61, no. 4. — P. 387–404.", "10.1080/02331934.2011.641126"),
  ("Huang S., Wan Z., Zhang J. An extended nonmonotone line search technique for large-scale unconstrained optimization // Journal of Computational and Applied Mathematics. — 2018. — Vol. 330. — P. 586–604.", "10.1016/j.cam.2017.09.026"),
  ("Goldberg D. What every computer scientist should know about floating-point arithmetic // ACM Computing Surveys. — 1991. — Vol. 23, no. 1. — P. 5–48.", "10.1145/103162.103163"),
  ("Xu Z., Yue Z. Global convergence of the general three-term conjugate gradient methods with the relaxed strong Wolfe line-search // Applied Mathematics. A Journal of Chinese Universities. — 2001. — Vol. 16, no. 1. — P. 58–62.", "10.1007/s11766-001-0037-8"),
  ("Asl A., Overton M. L. Analysis of the gradient method with an Armijo–Wolfe line search on a class of non-smooth convex functions // Optimization Methods and Software. — 2020. — Vol. 35, no. 2. — P. 223–242.", "10.1080/10556788.2019.1673388"),
  ("Burke J. V. Nonlinear Optimization. Math 408. — University of Washington, 2020. — Ch. 6.", "https://sites.math.washington.edu/~burke/crs/408/notes/Math408_W2020/math408text.pdf"),
  ("Dai Y.-H., Kou C.-X. A nonlinear conjugate gradient algorithm with an optimal property and an improved Wolfe line search // SIAM Journal on Optimization. — 2013. — Vol. 23, no. 1. — P. 296–320.", "10.1137/100813026"),
  ("Xu X., Kong F.-Y. New hybrid conjugate gradient methods with the generalized Wolfe line search // SpringerPlus. — 2016. — Vol. 5. — Art. 881.", "10.1186/s40064-016-2522-9"),
  ("Yu G., Guan L., Wei Z. Globally convergent Polak–Ribière–Polyak conjugate gradient methods under a modified Wolfe line search // Applied Mathematics and Computation. — 2009. — Vol. 215, no. 8. — P. 3082–3090.", "10.1016/j.amc.2009.09.063"),
  ("Chen Y.-Y., Du S.-Q. Nonlinear conjugate gradient methods with Wolfe type line search // Abstract and Applied Analysis. — 2013. — Art. 742815. — P. 1–5.", "10.1155/2013/742815"),
  ("Wei Z. X., Li G. Y., Qi L. Q. Global convergence of the Polak–Ribière–Polyak conjugate gradient method with an Armijo-type inexact line search for nonconvex unconstrained optimization problems // Mathematics of Computation. — 2008. — Vol. 77, no. 264. — P. 2173–2193.", "10.1090/S0025-5718-08-02031-0"),
  ("Yuan G., Wei Z., Lu X. Global convergence of BFGS and PRP methods under a modified weak Wolfe–Powell line search // Applied Mathematical Modelling. — 2017. — Vol. 47. — P. 811–825.", "10.1016/j.apm.2017.02.008"),
  ("Yuan G., Wang Z., Li P. A modified Broyden family algorithm with global convergence under a weak Wolfe-Powell line search for unconstrained nonconvex problems // Calcolo. — 2020. — Vol. 57, no. 4. — Art. 35.", "10.1007/s10092-020-00383-5"),
  ("Huang Y., Liu C. Dai-Kou type conjugate gradient methods with a line search only using gradient // Journal of Inequalities and Applications. — 2017. — Vol. 2017. — Art. 66.", "10.1186/s13660-017-1341-z"),
  ("Han X., Sun W., Dang C. Nonmonotone second-order Wolfe’s line search method for unconstrained optimization problems // Computers & Mathematics with Applications. — 2010. — Vol. 60, no. 9. — P. 2517–2525.", "10.1016/j.camwa.2010.08.002"),
  ("Bojari S., Eslahchi M. R. Global convergence of a family of modified BFGS methods under a modified weak-Wolfe–Powell line search for nonconvex functions // 4OR. — 2020. — Vol. 18, no. 2. — P. 219–244.", "10.1007/s10288-019-00412-2"),
  ("IEEE Std 754-2019. IEEE Standard for Floating-Point Arithmetic. — New York : IEEE, 2019. — P. 1–84.", "10.1109/IEEESTD.2019.8766229"),
  ("Kiefer J. Sequential minimax search for a maximum // Proceedings of the American Mathematical Society. — 1953. — Vol. 4, no. 3. — P. 502–506.", "10.1090/S0002-9939-1953-0055639-3"),
  ("Bertolazzi E. One-Dimensional Minimization : lectures for PhD course on numerical optimization. — Trento : Università di Trento, 2011. — 33 slides.", ""),
  ("Oliver L. T., Wilde D. J. Symmetric sequential minimax search for a maximum // The Fibonacci Quarterly. — 1964. — Vol. 2, no. 3. — P. 169–175.", "10.1080/00150517.1964.12431483"),
  ("NIST Digital Library of Mathematical Functions. Chapter 4. Elementary Functions / National Institute of Standards and Technology. — Текст : электронный.", "https://dlmf.nist.gov/4"),
)
#let source-list() = {
  set text(size: 12pt, lang: "en")
  set par(first-line-indent: 0pt, leading: .77em, spacing: .89em)
  for (i, ref) in sources.enumerate() {
    let (entry, id) = ref
    [#block(breakable: false)[
      #h(12.5mm)#(i+1).~#entry#{
        if id.starts-with("http") {
          [ — URL: #link(id, id.replace("/", "/\u{200B}")) (дата обращения #if id.contains("nist.gov") [20.12.2026] else [17.12.2026]).]
        } else if id != "" {
          [ — DOI #link("https://doi.org/" + id, box(id)).]
        }
      }
    ]#label("src" + str(i+1))]
  }
}
