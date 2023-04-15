Module.onRuntimeInitialized = () => { start(); }

// load  image

var grille = new Image();
grille.src = "grille.png";
var immutable_zero = new Image();
immutable_zero.src = "immutable_zero.png";
var immutable_one = new Image();
immutable_one.src = "immutable_one.png";
var zero = new Image();
zero.src = "zero.png"
var one = new Image();
one.src = "one.png"

function printGame(g) {

    var canvas = document.getElementById('mycanvas');
    var ctx = canvas.getContext('2d');
    var width = canvas.width;
    var height = canvas.height;
    var merge_width = width;
    var merge_height = height;
    var game_width = width - 2 * merge_width;
    var game_height = height - 2 * merge_height;
    var max_cols_rows = 6;
    var width_case = (width / 6);
    var height_case = (height / 6);
    

    ctx.clearRect(0, 0, width, height);

    ctx.save();
    ctx.strokeStyle = "white" ;

    var nb_rows = Module._nb_rows(g);
    var nb_cols = Module._nb_cols(g);

    for (i = 0; i < width ; i += width_case){
        for (j = 0; j < height ; j += height_case){
            ctx.strokeRect(i, j, width_case , height_case) ;
            ctx.drawImage(one, i , j, width_case, height_case);
        /*   
            var number = Module._get_number(g, row, col);
            var immutable = Module._is_immutable(g, row, col);
            var empty = Module._is_empty(g, row, col);
           
            if (immutable && number == 0)
                ctx.drawImage(immutable_zero, i , j, width_case, height_case);
            else if (immutable && number == 1)
                ctx.drawImage(immutable_one, i , j, width_case, height_case);
            else if (number == 0)
                ctx.drawImage(zero, i , j, width_case, height_case);
            else if (number == 1)
                ctx.drawImage(one, i , j, width_case, height_case);
            
         ctx.save();  
        */      
        }

    } 
    ctx.save();
    
	ctx.restore();

}

function start() {
    console.log("call start routine");
    var g = Module._new_default();
    drawCanvas(g);
    Module._delete(g);
}

window.addEventListener('load', windowLoad);
canvas.addEventListener('click', canvasClick);

function windowLoad() {
    console.log("window load");
    drawCanvas(g);
}

function canvasClick(event) {
    event.preventDefault(); // prevent default context menu to appear...
    // get relative cursor position in canvas
    console.log("left click at position:", event.offsetX, event.offsetY);
    // update position of mario image used by drawCanvas()
    /*dans quel case a-t-on cliqué ?*/
    drawCanvas(g);
}

function drawCanvas(g) {
    var canvas = document.getElementById('mycanvas');
    var ctx = canvas.getContext('2d');
    var width = canvas.width;
    var height = canvas.height;
    var nb_rows = Module._nb_rows(g);
    var nb_cols = Module._nb_cols(g);
    var merge_width = width;
    var merge_height = height;

    ctx.clearRect(0, 0, width, height);

    ctx.save();
    ctx.drawImage(grille, 0 , 0, width, height);
    ctx.strokeStyle = "white" ;
    for (i=0, x=0; i<width; i+=width/nb_rows, x++){
        for(j=0, y=0; j<height; j+=height/nb_cols, y++){
            ctx.strokeRect(i,j,width/nb_rows,height/nb_cols) ;
            if(Module._get_number(g, x, y) == 1 && Module._is_immutable(g, x, y))
                ctx.drawImage(immutable_one, j , i, width/nb_rows, height/nb_cols);
            if(Module._get_number(g, x, y) == 1 && !(Module._is_immutable(g, x, y)))
                ctx.drawImage(one, j , i, width/nb_rows, height/nb_cols);
            if(Module._get_number(g, x, y) == 0 && Module._is_immutable(g, x, y))
                ctx.drawImage(immutable_zero, j , i, width/nb_rows, height/nb_cols);
            if(Module._get_number(g, x, y) == 0 && !(Module._is_immutable(g, x, y)))
                ctx.drawImage(zero, j , i, width/nb_rows, height/nb_cols);
        }
    }
    ctx.restore();
}