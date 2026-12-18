
;(function( jQuery, window ) {
  "use strict";

  // Bootstrap 3 Carousel interval
	$('.carousel').carousel({
		interval: 8000
	})
  
  //------------- FEATURED CAROUSEL -------------
  // combine animate with jQuery or add your own CSS rules
  $('.slider-box .carousel-caption').addClass('animated fadeInUp');
  $('.slider-box .carousel-caption h1').addClass('animated fadeInUp');
  $('.slider-box .carousel-caption p').addClass('animated fadeInUp');
  $('.slider-box .carousel-caption .btn-featurebox').addClass('animated fadeInUp');   

  // ---------- NEWS: WebShare / Copy link (TikTok & Instagram icons) ----------
  function gpCopyToClipboard(text) {
    try {
      if (navigator.clipboard && navigator.clipboard.writeText) {
        return navigator.clipboard.writeText(text);
      }
    } catch (e) {}

    // Fallback
    var ta = document.createElement('textarea');
    ta.value = text;
    ta.setAttribute('readonly', '');
    ta.style.position = 'absolute';
    ta.style.left = '-9999px';
    document.body.appendChild(ta);
    ta.select();
    try { document.execCommand('copy'); } catch (e) {}
    document.body.removeChild(ta);
    return Promise.resolve();
  }

  jQuery(document).on('click', 'a.ns-webshare', function(e){
    e.preventDefault();

    var url = jQuery(this).data('url') || window.location.href;
    var title = jQuery(this).data('title') || document.title;

    if (navigator.share) {
      navigator.share({ title: title, url: url }).catch(function(){});
      return;
    }

    gpCopyToClipboard(url).then(function(){
      // tiny, non-intrusive feedback
      jQuery(e.currentTarget).attr('title', 'Link copied!');
    });
  });
  
})( jQuery, window );
