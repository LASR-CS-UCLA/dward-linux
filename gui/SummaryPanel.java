import java.util.*;
import javax.swing.*;
import javax.swing.event.*;
import java.awt.event.*;
import java.awt.*;
import java.awt.geom.*;
import java.io.*;

/* Class that draws flow of packets as a graph representation */
class SummaryPanel extends JPanel 
{
    boolean changed;
    int curtime;
    Node node;
    Vector goodfw;
    Vector goodd;
    Vector badfw;
    Vector badd;
    int pos;
    int start;
    int mins;
    int secs; 
    int start_time;  
    int oldmax;
    int offset;
    String uplabel,lowlabel;
    Dimension old;
    boolean isVisible;
    String ylab;   
    boolean active;
    Point showPoint;
    
    public SummaryPanel(Node n) {
	node = n;
	start_time = -1;
	curtime = 0; 
	setBackground(Color.white);
	changed = false;
	pos = 0;
	goodfw = new Vector(10000);
	goodd = new Vector(10000);
	badfw = new Vector(10000);
	badd = new Vector(10000);
	uplabel = new String("Good traffic");
	lowlabel = new String("Bad traffic");
	old = getSize();
	oldmax = 0;
	isVisible = false;
	ylab = new String("");
	active = true;
    } 

    /* Insert new values in vectors */
    public void handlePackets(int time, int good, int bad)
    {
    }

    /* Function that paints the graph */
    public void repaint(Rectangle r) {	
	Graphics g = getGraphics();
	Dimension d = getSize();
	int max = 0;

	g.setColor(Color.red);
	g.drawLine(0,0,100,100);
	System.out.println("Repainted");
	/* Number of points on x axis */
	int num;
	if (goodfw.size() > badfw.size())
	    num = goodfw.size();
	else 
	    num = badfw.size();
	int xdist = (d.width-30)/num;
	int ly1=-1, ly2=-1, ly3=-1,ly4=-1, ly5=-1;
	int lx1=-1, lx2=-1, lx3=-1,lx4=-1, lx5=-1;
	
	/* find the maixmum value - all y axis will be scaled to that */
	for (int i=0;i<num;i++)    
	    {
		if (goodfw.size()>i 
		    && goodfw.get(goodfw.size()-i-1)!=null
		    && ((Integer)(goodfw.get(goodfw.size()-i-1)))
		    .intValue() > max)
		    max = ((Integer)goodfw.get(goodfw.size()-i-1)).intValue();
		if (badfw.size()>i 
		    && badfw.get(badfw.size()-i-1)!=null 
		    &&  ((Integer)badfw.get(badfw.size()-i-1))
		    .intValue() > max)
		    max = ((Integer)badfw.get(badfw.size()-i-1)).intValue();
		if (badd.size()>i 
		    && badd.get(badd.size()-i-1)!=null 
		    &&  ((Integer)badd.get(badd.size()-i-1))
		    .intValue() > max)
		    max = ((Integer)badd.get(badd.size()-i-1)).intValue();
		if (goodd.size()>i 
		    && goodd.get(badd.size()-i-1)!=null 
		    &&  ((Integer)goodd.get(goodd.size()-i-1))
		    .intValue() > max)
		    max = ((Integer)goodd.get(goodd.size()-i-1)).intValue();
	    }

	if (max == 0)
	    max = 10;
	int dd = 2;
	int k=1000000;
	while(k>10)
	    {
		if (k>=max && k/dd<max)
		break;
		k =  k/dd;
		if (dd==2)
		    dd=5;
		else
		    dd=2;
	    }
	max = k;
	if (g!=null)
	    {
		/* Draw background, axis and labels */
		g.setColor(Color.white);
		g.fillRect(30,d.height/2-10,d.width-30,10);
		g.fillRect(30,d.height-10,d.width-30,10);
		g.fillRect(d.width-100,0,100,30);
		if (old != null && d.width != old.width && d.height != old.height)
		    g.fillRect(0,0,d.width, d.height);
		else
		    {
			g.fillRect(30,20,d.width-30, d.height/2-30);
			g.fillRect(30,d.height/2+20,d.width-30, d.height/2-30);
			if (max != oldmax)
			    g.fillRect(0,0,30,d.height);
		    }
		oldmax = max;
		g.setColor(Color.black);
		old = d;	 
		g.drawLine(30,d.height/2-10,d.width-10,d.height/2-10);
		g.drawLine(30,20,30,d.height/2-10);
		g.drawLine(30,d.height-10,d.width-10,d.height-10);
		g.drawLine(30,d.height/2+20,30,d.height-10);
		g.drawString("sec",d.width-30,d.height/2-15);
		g.drawString("sec",d.width-30,d.height-15);
		FontMetrics fmt = g.getFontMetrics();
		int w = fmt.stringWidth(uplabel)+2;
		g.drawString(uplabel,(d.width-20)/2-w/2,17);
		w = fmt.stringWidth(lowlabel)+2;
		g.drawString(lowlabel,(d.width-20)/2-w/2,d.height/2+17);
		
		double scale=10;
		int size = d.height/2-30;
		String ss = new String();
		String rs = new String();
		String rls = new String();
		for (int i=0;i<num;i++)    
		    {
			/* Draw x axis labels */
			Font fm = new Font("SansSerif", Font.PLAIN, 10);
			g.setFont(fm);
			g.drawLine(30+i*xdist,d.height/2-8, 30+i*10, d.height/2-12);
			g.drawLine(30+i*xdist,d.height-8, 30+i*10, d.height-12);
			if ((curtime-num+i)%10 == 0 && (curtime-num+i)>=0)
			    {
				int m = (curtime-num+i)/60;
				String t;
				if (m!=0)
				    if ((curtime-num+i)%60 != 0)
					t = new String
					    (""+m+":"+((curtime-num+i)%60));
				    else
					t = new String(""+m+":00");
				else 
				    t = new String(""+(curtime-num+i));
				g.setColor(Color.black);
				g.drawString(t,30+i*10,d.height/2);
				g.drawString(t,30+i*10,d.height);
				g.setColor(Color.red);
			    }
			g.setColor(Color.red);
			int y1, y2, index;
			/* Draw lines */
			if (goodfw.size() >= (num-i))
			    {
				index = goodfw.size()-(num-i);
				if (goodfw.get(index)!=null)
				    {
					y1 = (int)
					    (size*((Integer)goodfw.get(index))
					     .intValue()/max);
					if (y1>size)
					    y1 = size;
					if (ly1 == -1)
					    {
						ly1 = y1;
						lx1 = 30+i*xdist; 
					    }
					g.drawLine(lx1,d.height/2-10-ly1,
						   30+i*10,d.height/2-10-y1);
					g.drawLine(lx1,d.height/2-11-ly1,
						   30+i*10,d.height/2-11-y1);
					if (showPoint != null)
					    {
						if(showPoint.getX()>=30+i*10 
						   && showPoint.getX()<40+i*10)
						    {
							ss = new String
							    (""+((Integer)goodfw
								 .get(index))
							     .intValue()); 
						    }
					    }
					ly1 = y1;
					lx1 = 30+i*10;
				    }
				else
				    ly1 = -1;
			    }
			if (badfw.size() >= (num-i))
			    {
				index = badfw.size()-(num-i);
				if (badfw.get(index)!=null)
				    {
					y1 = (int)
					    (size*((Integer)badfw.get(index))
					     .intValue()/max);
					if (y1>size)
					    y1 = size;
					if (ly2 == -1)
					    {
						ly2 = y1;
						lx2 = 30+i*10; 
					    }
					g.drawLine(lx2,d.height-10-ly2,
						   30+i*10,d.height-10-y1);
					g.drawLine(lx2,d.height-11-ly2,
						   30+i*10,d.height-11-y1);
					ly2 = y1;
					lx2 = 30+i*10;
				    }
				else
				    ly2 = -1;
			    }
			g.setColor(Color.blue);
			if (badd.size() >= (num-i))
			    {
				index = badd.size()-(num-i);
				if (badd.get(index)!=null)
				    {
					y1 = (int)(size
						   *((Integer)badd.get(index))
						   .intValue()/max);
					if (y1>size)
					    y1 = size;
					if (ly3 == -1)
					    {
						ly3 = y1;
						lx3 = 30+i*10;
					    }
					g.drawLine(lx3,d.height-10-ly3,
						   30+i*10,d.height-10-y1);
					g.drawLine(lx3,d.height-11-ly3,
						   30+i*10,d.height-11-y1);
					ly3 = y1;
					lx3 = 30+i*10;
				    }
				else
				    ly3 = -1;
			    }
			g.setColor(Color.black);
		    }
		int div;
		if (max>=1000)
		    div = 1000;
		else
		    div = 1;
		Font ftm = new Font("SansSerif", Font.PLAIN, 12);
		g.setFont(ftm);
		
		if(div == 1000)
		    {
			if (!ylab.equals("KBps"))
			    {
				if(!ylab.equals(""))
				    {
					g.setColor(Color.white);
					g.drawString(ylab,40,18);
					g.drawString(ylab,40,d.height/2+18);
				    }
				ylab = new String("KBps");
			    }	
		    }
		else
		    {
			if (!ylab.equals("Bps"))
			    {
				if(!ylab.equals(""))
				    {
					g.setColor(Color.white);
					g.drawString(ylab,40,18);
					g.drawString(ylab,40,d.height/2+18);
				    }
				ylab = new String("Bps");
			    }	
		    }
		g.setColor(Color.black);
		g.drawString(ylab,40,18);
		g.drawString(ylab,40,d.height/2+18);
		
		Font fm = new Font("SansSerif", Font.PLAIN, 10);
		g.setFont(fm);
		
		double pos = d.height/2-10;
		String s;
		int offset;
		if (max/div < 10)
		    offset = fmt.stringWidth(" 5"+max/div);
		else
		    offset = fmt.stringWidth(""+max/div);
		for(int j=0;j<=max;j+=max/scale)
		    {
			if (max/div < 10)
			    {
				s = new String(""+((double)j/div));
				g.drawString(s,30-offset,(int)pos);
				g.drawString(s,30-offset,d.height/2+(int)pos);
			    }
			else
			    {
				s = new String(""+j/div);
				g.drawString(s,32-offset,(int)pos);
				g.drawString(s,32-offset,d.height/2+(int)pos);
			    }
			g.drawLine(28,(int)pos,30,(int)pos);
			g.drawLine(28,(int)pos+d.height/2,30,(int)pos+d.height/2);
			pos-=((double)(d.height/2-30)/(scale));
		    }
	    }
    } 
}

  







